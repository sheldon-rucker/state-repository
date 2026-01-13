#ifndef STATE_REPO_EXCEPTIONS_HPP
#define STATE_REPO_EXCEPTIONS_HPP

#include <stdexcept>

namespace state_repo {

/// Base exception class for all state repository errors.
class StateRepoError : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

/// Exception thrown when a socket connection fails.
class ConnectionError : public StateRepoError {
    using StateRepoError::StateRepoError;
};

/// Exception thrown when the server response is malformed or unexpected.
class ProtocolError : public StateRepoError {
    using StateRepoError::StateRepoError;
};

}  // namespace state_repo

#endif  // STATE_REPO_EXCEPTIONS_HPP
