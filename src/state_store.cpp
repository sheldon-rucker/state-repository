#include "state_store.hpp"

namespace state_repo {

void StateStore::set(const std::string& key, const std::string& value)
{
    std::unique_lock lock(mutex_);
    data_[key] = value;
}

std::optional<std::string> StateStore::get(const std::string& key) const
{
    std::shared_lock lock(mutex_);
    auto it = data_.find(key);
    if (it != data_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<std::string> StateStore::list() const
{
    std::shared_lock lock(mutex_);
    std::vector<std::string> keys;
    keys.reserve(data_.size());
    for (const auto& [key, value] : data_) {
        keys.push_back(key);
    }
    return keys;
}

bool StateStore::remove(const std::string& key)
{
    std::unique_lock lock(mutex_);
    return data_.erase(key) > 0;
}

size_t StateStore::size() const
{
    std::shared_lock lock(mutex_);
    return data_.size();
}

}  // namespace state_repo
