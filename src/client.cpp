#include "client.hpp"

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <sstream>

#include "exceptions.hpp"

namespace state_repo {

Client::Client(const std::string& socket_path)
    : socket_path_(socket_path)
    , socket_fd_(-1)
{
}

Client::~Client()
{
    disconnect();
}

void Client::connect()
{
    if (socket_fd_ >= 0) {
        return;  // Already connected
    }

    socket_fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd_ < 0) {
        throw ConnectionError("Failed to create socket: " + std::string(strerror(errno)));
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, socket_path_.c_str(), sizeof(addr.sun_path) - 1);

    if (::connect(socket_fd_, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) < 0) {
        close(socket_fd_);
        socket_fd_ = -1;
        throw ConnectionError("Failed to connect to server: " + std::string(strerror(errno)));
    }
}

void Client::disconnect()
{
    if (socket_fd_ >= 0) {
        close(socket_fd_);
        socket_fd_ = -1;
        read_buffer_.clear();
    }
}

bool Client::isConnected() const
{
    return socket_fd_ >= 0;
}

void Client::set(const std::string& key, const std::string& value)
{
    std::string request = "SET " + key + " " + value + "\n";
    std::string response = sendRequest(request);

    if (response == "OK") {
        return;
    }

    if (response.substr(0, 6) == "ERROR ") {
        throw ProtocolError(response.substr(6));
    }

    throw ProtocolError("Unexpected response: " + response);
}

std::optional<std::string> Client::get(const std::string& key)
{
    std::string request = "GET " + key + "\n";
    std::string response = sendRequest(request);

    if (response == "NOT_FOUND") {
        return std::nullopt;
    }

    if (response.substr(0, 6) == "VALUE ") {
        return response.substr(6);
    }

    if (response.substr(0, 6) == "ERROR ") {
        throw ProtocolError(response.substr(6));
    }

    throw ProtocolError("Unexpected response: " + response);
}

std::vector<std::string> Client::list()
{
    std::string request = "LIST\n";
    std::string response = sendRequest(request);

    if (response.substr(0, 6) != "COUNT ") {
        if (response.substr(0, 6) == "ERROR ") {
            throw ProtocolError(response.substr(6));
        }
        throw ProtocolError("Unexpected response: " + response);
    }

    size_t count = std::stoul(response.substr(6));
    std::vector<std::string> keys;
    keys.reserve(count);

    for (size_t i = 0; i < count; ++i) {
        keys.push_back(readLine());
    }

    return keys;
}

bool Client::remove(const std::string& key)
{
    std::string request = "DELETE " + key + "\n";
    std::string response = sendRequest(request);

    if (response == "OK") {
        return true;
    }

    if (response == "NOT_FOUND") {
        return false;
    }

    if (response.substr(0, 6) == "ERROR ") {
        throw ProtocolError(response.substr(6));
    }

    throw ProtocolError("Unexpected response: " + response);
}

std::string Client::sendRequest(const std::string& request)
{
    if (socket_fd_ < 0) {
        throw ConnectionError("Not connected to server");
    }

    ssize_t bytes_written = write(socket_fd_, request.c_str(), request.length());
    if (bytes_written < 0) {
        throw ConnectionError("Failed to send request: " + std::string(strerror(errno)));
    }

    if (static_cast<size_t>(bytes_written) != request.length()) {
        throw ConnectionError("Incomplete write to socket");
    }

    return readLine();
}

std::string Client::readLine()
{
    while (true) {
        // Check if we have a complete line in the buffer
        size_t newline_pos = read_buffer_.find('\n');
        if (newline_pos != std::string::npos) {
            std::string line = read_buffer_.substr(0, newline_pos);
            read_buffer_ = read_buffer_.substr(newline_pos + 1);

            // Remove carriage return if present
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }

            return line;
        }

        // Read more data from socket
        char chunk[1024];
        ssize_t bytes_read = read(socket_fd_, chunk, sizeof(chunk) - 1);

        if (bytes_read < 0) {
            throw ConnectionError("Failed to read from socket: " + std::string(strerror(errno)));
        }

        if (bytes_read == 0) {
            throw ConnectionError("Server closed connection");
        }

        chunk[bytes_read] = '\0';
        read_buffer_ += chunk;
    }
}

}  // namespace state_repo
