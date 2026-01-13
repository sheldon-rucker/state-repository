#ifndef STATE_REPO_PROTOCOL_HPP
#define STATE_REPO_PROTOCOL_HPP

#include <string>
#include <vector>

namespace state_repo {

/// Maximum length for keys (256 characters).
constexpr size_t MAX_KEY_LENGTH = 256;

/// Maximum length for values (64KB).
constexpr size_t MAX_VALUE_LENGTH = 65536;

/// Maximum length for a single protocol line.
constexpr size_t MAX_LINE_LENGTH = MAX_KEY_LENGTH + MAX_VALUE_LENGTH + 16;

/// Maximum number of concurrent client connections.
constexpr size_t MAX_CONCURRENT_CLIENTS = 100;

/// Command types supported by the protocol.
enum class Command {
    SET,
    GET,
    LIST,
    DELETE,
    UNKNOWN
};

/// Parsed request from a client.
struct Request {
    Command command;
    std::string key;
    std::string value;
};

/// Response types for protocol responses.
enum class ResponseType {
    OK,
    VALUE,
    NOT_FOUND,
    COUNT,
    ERROR
};

/// Parses a protocol request line into a Request struct.
///
/// @param line The raw input line (without trailing newline)
/// @return Parsed Request with command type and arguments
Request parseRequest(const std::string& line);

/// Formats an OK response.
///
/// @return "OK\n"
std::string formatOk();

/// Formats a VALUE response.
///
/// @param value The value to include
/// @return "VALUE <value>\n"
std::string formatValue(const std::string& value);

/// Formats a NOT_FOUND response.
///
/// @return "NOT_FOUND\n"
std::string formatNotFound();

/// Formats a COUNT response with a list of keys.
///
/// @param keys The keys to include
/// @return "COUNT <n>\n<key1>\n<key2>\n..."
std::string formatList(const std::vector<std::string>& keys);

/// Formats an ERROR response.
///
/// @param message The error message
/// @return "ERROR <message>\n"
std::string formatError(const std::string& message);

/// Validates a key according to protocol rules.
///
/// Keys must be 1-256 characters, no whitespace or newlines.
///
/// @param key The key to validate
/// @return Empty string if valid, error message otherwise
std::string validateKey(const std::string& key);

/// Validates a value according to protocol rules.
///
/// Values must be 0-65536 characters, no newlines.
///
/// @param value The value to validate
/// @return Empty string if valid, error message otherwise
std::string validateValue(const std::string& value);

}  // namespace state_repo

#endif  // STATE_REPO_PROTOCOL_HPP
