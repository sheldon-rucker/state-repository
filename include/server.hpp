#ifndef STATE_REPO_SERVER_HPP
#define STATE_REPO_SERVER_HPP

#include <atomic>
#include <string>
#include <thread>
#include <vector>
#include <mutex>

#include "state_store.hpp"

namespace state_repo {

/// Unix domain socket server for the state repository.
///
/// Manages a listening socket and spawns a thread per client connection.
/// Thread-safe and supports graceful shutdown via stop().
class Server {
public:
    /// Constructs a server with the given socket path and state store.
    ///
    /// @param socket_path Path to the Unix domain socket file
    /// @param store Reference to the StateStore for data operations
    Server(const std::string& socket_path, StateStore& store);

    /// Destructor ensures the server is stopped and socket is cleaned up.
    ~Server();

    // Non-copyable
    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    /// Starts the server, listening for connections.
    ///
    /// This call blocks until stop() is called from another thread.
    /// Creates the socket file at the configured path.
    ///
    /// @throws ConnectionError if socket creation or binding fails
    void start();

    /// Signals the server to stop accepting new connections.
    ///
    /// Existing client connections will complete their current operation.
    /// The socket file is removed upon shutdown.
    void stop();

    /// Returns whether the server is currently running.
    bool isRunning() const;

    /// Returns the number of currently connected clients.
    size_t clientCount() const;

private:
    /// Handles a single client connection.
    void handleClient(int client_fd);

    /// Processes a single request and returns the response.
    std::string processRequest(const std::string& line);

    std::string socket_path_;
    StateStore& store_;
    int server_fd_;
    std::atomic<bool> running_;
    std::atomic<size_t> client_count_;
    mutable std::mutex clients_mutex_;
    std::vector<std::thread> client_threads_;
};

/// Installs signal handlers for graceful server shutdown.
///
/// Handles SIGINT and SIGTERM to call the provided callback.
/// The callback should call Server::stop().
///
/// @param shutdown_callback Function to call when shutdown signal received
void installSignalHandlers(std::function<void()> shutdown_callback);

}  // namespace state_repo

#endif  // STATE_REPO_SERVER_HPP
