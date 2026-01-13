#ifndef STATE_REPO_STATE_STORE_HPP
#define STATE_REPO_STATE_STORE_HPP

#include <optional>
#include <shared_mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace state_repo {

/// Thread-safe in-memory key-value store for string pairs.
///
/// This class provides a simple key-value storage mechanism with
/// thread-safe operations using a shared mutex for read-write locking.
/// Multiple readers can access the store simultaneously, but writes
/// require exclusive access.
class StateStore {
public:
    /// Default constructor creates an empty store.
    StateStore() = default;

    /// Sets a key-value pair in the store.
    ///
    /// If the key already exists, its value is updated.
    ///
    /// @param key The key to set (must not be empty)
    /// @param value The value to associate with the key
    void set(const std::string& key, const std::string& value);

    /// Retrieves the value associated with a key.
    ///
    /// @param key The key to look up
    /// @return The value if found, std::nullopt otherwise
    std::optional<std::string> get(const std::string& key) const;

    /// Returns a list of all keys in the store.
    ///
    /// The order of keys is not guaranteed.
    ///
    /// @return A vector containing all keys
    std::vector<std::string> list() const;

    /// Removes a key-value pair from the store.
    ///
    /// @param key The key to remove
    /// @return true if the key was found and removed, false otherwise
    bool remove(const std::string& key);

    /// Returns the number of key-value pairs in the store.
    ///
    /// @return The current size of the store
    size_t size() const;

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, std::string> data_;
};

}  // namespace state_repo

#endif  // STATE_REPO_STATE_STORE_HPP
