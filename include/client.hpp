#ifndef STATE_REPO_CLIENT_HPP
#define STATE_REPO_CLIENT_HPP

#include <optional>
#include <string>
#include <vector>

namespace state_repo {

/// Client for connecting to a state repository server.
///
/// Provides a high-level interface for interacting with the server
/// via Unix domain sockets. All methods throw ConnectionError on
/// socket failures and ProtocolError on malformed responses.
class Client {
public:
    /// Constructs a client for the given socket path.
    ///
    /// @param socket_path Path to the Unix domain socket file
    explicit Client(const std::string& socket_path);

    /// Destructor ensures the connection is closed.
    ~Client();

    // Non-copyable
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;

    /// Connects to the server.
    ///
    /// @throws ConnectionError if connection fails
    void connect();

    /// Disconnects from the server.
    void disconnect();

    /// Returns whether the client is connected.
    bool isConnected() const;

    /// Sets a key-value pair on the server.
    ///
    /// @param key The key to set
    /// @param value The value to associate with the key
    /// @throws ConnectionError if not connected or socket error
    /// @throws ProtocolError if server returns an error
    void set(const std::string& key, const std::string& value);

    /// Gets the value for a key from the server.
    ///
    /// @param key The key to look up
    /// @return The value if found, std::nullopt if not found
    /// @throws ConnectionError if not connected or socket error
    /// @throws ProtocolError if server returns an unexpected response
    std::optional<std::string> get(const std::string& key);

    /// Lists all keys on the server.
    ///
    /// @return A vector of all keys
    /// @throws ConnectionError if not connected or socket error
    /// @throws ProtocolError if server returns an unexpected response
    std::vector<std::string> list();

    /// Removes a key from the server.
    ///
    /// @param key The key to remove
    /// @return true if the key was found and removed, false if not found
    /// @throws ConnectionError if not connected or socket error
    /// @throws ProtocolError if server returns an unexpected response
    bool remove(const std::string& key);

private:
    /// Sends a request and receives the response.
    std::string sendRequest(const std::string& request);

    /// Reads a line from the socket.
    std::string readLine();

    std::string socket_path_;
    int socket_fd_;
    std::string read_buffer_;
};

}  // namespace state_repo

#endif  // STATE_REPO_CLIENT_HPP
