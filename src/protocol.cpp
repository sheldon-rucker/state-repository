#include "protocol.hpp"

#include <algorithm>
#include <sstream>

namespace state_repo {

namespace {

/// Trims leading whitespace from a string.
std::string ltrim(const std::string& s)
{
    auto it = std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    });
    return std::string(it, s.end());
}

/// Checks if a string contains whitespace.
bool containsWhitespace(const std::string& s)
{
    return std::any_of(s.begin(), s.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
}

/// Checks if a string contains a newline character.
bool containsNewline(const std::string& s)
{
    return s.find('\n') != std::string::npos || s.find('\r') != std::string::npos;
}

}  // namespace

Request parseRequest(const std::string& line)
{
    Request req{Command::UNKNOWN, "", ""};

    if (line.empty()) {
        return req;
    }

    // Find the command (first word)
    size_t cmd_end = line.find(' ');
    std::string cmd_str;
    std::string rest;

    if (cmd_end == std::string::npos) {
        cmd_str = line;
    } else {
        cmd_str = line.substr(0, cmd_end);
        rest = ltrim(line.substr(cmd_end + 1));
    }

    // Parse command
    if (cmd_str == "SET") {
        req.command = Command::SET;

        // SET requires key and value
        if (rest.empty()) {
            req.command = Command::UNKNOWN;
            return req;
        }

        // Find key (first token) and value (rest)
        size_t key_end = rest.find(' ');
        if (key_end == std::string::npos) {
            // No value provided
            req.command = Command::UNKNOWN;
            return req;
        }

        req.key = rest.substr(0, key_end);
        req.value = rest.substr(key_end + 1);

    } else if (cmd_str == "GET") {
        req.command = Command::GET;

        if (rest.empty()) {
            req.command = Command::UNKNOWN;
            return req;
        }

        // GET key should not contain spaces
        if (containsWhitespace(rest)) {
            req.command = Command::UNKNOWN;
            return req;
        }

        req.key = rest;

    } else if (cmd_str == "LIST") {
        req.command = Command::LIST;
        // LIST takes no arguments

    } else if (cmd_str == "DELETE") {
        req.command = Command::DELETE;

        if (rest.empty()) {
            req.command = Command::UNKNOWN;
            return req;
        }

        // DELETE key should not contain spaces
        if (containsWhitespace(rest)) {
            req.command = Command::UNKNOWN;
            return req;
        }

        req.key = rest;
    }

    return req;
}

std::string formatOk()
{
    return "OK\n";
}

std::string formatValue(const std::string& value)
{
    return "VALUE " + value + "\n";
}

std::string formatNotFound()
{
    return "NOT_FOUND\n";
}

std::string formatList(const std::vector<std::string>& keys)
{
    std::ostringstream oss;
    oss << "COUNT " << keys.size() << "\n";
    for (const auto& key : keys) {
        oss << key << "\n";
    }
    return oss.str();
}

std::string formatError(const std::string& message)
{
    return "ERROR " + message + "\n";
}

std::string validateKey(const std::string& key)
{
    if (key.empty()) {
        return "key_empty";
    }

    if (key.length() > MAX_KEY_LENGTH) {
        return "key_too_long";
    }

    if (containsWhitespace(key)) {
        return "key_contains_whitespace";
    }

    if (containsNewline(key)) {
        return "key_contains_newline";
    }

    return "";
}

std::string validateValue(const std::string& value)
{
    if (value.length() > MAX_VALUE_LENGTH) {
        return "value_too_long";
    }

    if (containsNewline(value)) {
        return "value_contains_newline";
    }

    return "";
}

}  // namespace state_repo
