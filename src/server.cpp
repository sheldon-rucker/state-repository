#include "server.hpp"

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <signal.h>

#include <cerrno>
#include <cstring>
#include <functional>
#include <iostream>
#include <sstream>

#include "exceptions.hpp"
#include "protocol.hpp"

namespace state_repo {

namespace {

// Global shutdown callback for signal handler
std::function<void()> g_shutdown_callback;

void signalHandler(int signum)
{
    (void)signum;
    if (g_shutdown_callback) {
        g_shutdown_callback();
    }
}

}  // namespace

Server::Server(const std::string& socket_path, StateStore& store)
    : socket_path_(socket_path)
    , store_(store)
    , server_fd_(-1)
    , running_(false)
    , client_count_(0)
{
}

Server::~Server()
{
    stop();

    // Wait for all client threads to finish
    std::lock_guard<std::mutex> lock(clients_mutex_);
    for (auto& thread : client_threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void Server::start()
{
    // Remove existing socket file if present
    unlink(socket_path_.c_str());

    // Create socket
    server_fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd_ < 0) {
        throw ConnectionError("Failed to create socket: " + std::string(strerror(errno)));
    }

    // Bind to socket path
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, socket_path_.c_str(), sizeof(addr.sun_path) - 1);

    if (bind(server_fd_, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
        close(server_fd_);
        throw ConnectionError("Failed to bind socket: " + std::string(strerror(errno)));
    }

    // Listen for connections
    if (listen(server_fd_, 5) < 0) {
        close(server_fd_);
        unlink(socket_path_.c_str());
        throw ConnectionError("Failed to listen on socket: " + std::string(strerror(errno)));
    }

    running_ = true;
    std::cout << "Server listening on " << socket_path_ << std::endl;

    // Accept connections
    while (running_) {
        // Use select with timeout to allow checking running_ flag
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_fd_, &read_fds);

        struct timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int result = select(server_fd_ + 1, &read_fds, nullptr, nullptr, &timeout);
        if (result < 0) {
            if (errno == EINTR) {
                continue;  // Interrupted by signal, check running_ flag
            }
            break;
        }

        if (result == 0) {
            continue;  // Timeout, check running_ flag
        }

        int client_fd = accept(server_fd_, nullptr, nullptr);
        if (client_fd < 0) {
            if (errno == EINTR) {
                continue;
            }
            std::cerr << "Accept failed: " << strerror(errno) << std::endl;
            continue;
        }

        // Check client limit
        if (client_count_ >= MAX_CONCURRENT_CLIENTS) {
            std::cerr << "Max clients reached, rejecting connection" << std::endl;
            close(client_fd);
            continue;
        }

        // Spawn thread to handle client
        {
            std::lock_guard<std::mutex> lock(clients_mutex_);
            client_threads_.emplace_back(&Server::handleClient, this, client_fd);
        }
    }

    // Cleanup
    close(server_fd_);
    unlink(socket_path_.c_str());
    std::cout << "Server stopped" << std::endl;
}

void Server::stop()
{
    running_ = false;
}

bool Server::isRunning() const
{
    return running_;
}

size_t Server::clientCount() const
{
    return client_count_;
}

void Server::handleClient(int client_fd)
{
    ++client_count_;

    std::string buffer;
    char chunk[1024];

    while (running_) {
        ssize_t bytes_read = read(client_fd, chunk, sizeof(chunk) - 1);
        if (bytes_read <= 0) {
            break;  // Connection closed or error
        }

        chunk[bytes_read] = '\0';
        buffer += chunk;

        // Process complete lines
        size_t newline_pos;
        while ((newline_pos = buffer.find('\n')) != std::string::npos) {
            std::string line = buffer.substr(0, newline_pos);
            buffer = buffer.substr(newline_pos + 1);

            // Remove carriage return if present
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            // Check line length
            if (line.length() > MAX_LINE_LENGTH) {
                std::string response = formatError("line_too_long");
                write(client_fd, response.c_str(), response.length());
                close(client_fd);
                --client_count_;
                return;
            }

            std::string response = processRequest(line);
            write(client_fd, response.c_str(), response.length());
        }
    }

    close(client_fd);
    --client_count_;
}

std::string Server::processRequest(const std::string& line)
{
    Request req = parseRequest(line);

    switch (req.command) {
        case Command::SET: {
            // Validate key and value
            std::string key_error = validateKey(req.key);
            if (!key_error.empty()) {
                return formatError(key_error);
            }

            std::string value_error = validateValue(req.value);
            if (!value_error.empty()) {
                return formatError(value_error);
            }

            store_.set(req.key, req.value);
            return formatOk();
        }

        case Command::GET: {
            std::string key_error = validateKey(req.key);
            if (!key_error.empty()) {
                return formatError(key_error);
            }

            auto value = store_.get(req.key);
            if (value.has_value()) {
                return formatValue(value.value());
            }
            return formatNotFound();
        }

        case Command::LIST: {
            auto keys = store_.list();
            return formatList(keys);
        }

        case Command::DELETE: {
            std::string key_error = validateKey(req.key);
            if (!key_error.empty()) {
                return formatError(key_error);
            }

            if (store_.remove(req.key)) {
                return formatOk();
            }
            return formatNotFound();
        }

        case Command::UNKNOWN:
        default:
            return formatError("invalid_command");
    }
}

void installSignalHandlers(std::function<void()> shutdown_callback)
{
    g_shutdown_callback = shutdown_callback;

    struct sigaction sa;
    sa.sa_handler = signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT, &sa, nullptr);
    sigaction(SIGTERM, &sa, nullptr);
}

}  // namespace state_repo
