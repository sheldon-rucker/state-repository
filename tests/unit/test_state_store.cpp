#include <gtest/gtest.h>

#include <algorithm>
#include <thread>
#include <vector>

#include "state_store.hpp"

namespace state_repo::test {

class StateStoreTest : public ::testing::Test {
protected:
    StateStore store_;
};

TEST_F(StateStoreTest, Set_ValidKeyValue_StoresSuccessfully)
{
    store_.set("key1", "value1");
    EXPECT_EQ(store_.size(), 1);
}

TEST_F(StateStoreTest, Get_ExistingKey_ReturnsValue)
{
    store_.set("foo", "bar");
    auto result = store_.get("foo");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "bar");
}

TEST_F(StateStoreTest, Get_NonExistentKey_ReturnsNullopt)
{
    auto result = store_.get("nonexistent");
    EXPECT_FALSE(result.has_value());
}

TEST_F(StateStoreTest, Set_ExistingKey_UpdatesValue)
{
    store_.set("key", "original");
    store_.set("key", "updated");
    auto result = store_.get("key");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "updated");
    EXPECT_EQ(store_.size(), 1);
}

TEST_F(StateStoreTest, List_EmptyStore_ReturnsEmptyVector)
{
    auto keys = store_.list();
    EXPECT_TRUE(keys.empty());
}

TEST_F(StateStoreTest, List_MultipleKeys_ReturnsAllKeys)
{
    store_.set("apple", "1");
    store_.set("banana", "2");
    store_.set("cherry", "3");

    auto keys = store_.list();
    EXPECT_EQ(keys.size(), 3);

    std::sort(keys.begin(), keys.end());
    EXPECT_EQ(keys[0], "apple");
    EXPECT_EQ(keys[1], "banana");
    EXPECT_EQ(keys[2], "cherry");
}

TEST_F(StateStoreTest, Remove_ExistingKey_ReturnsTrueAndRemoves)
{
    store_.set("to_delete", "value");
    EXPECT_TRUE(store_.remove("to_delete"));
    EXPECT_FALSE(store_.get("to_delete").has_value());
    EXPECT_EQ(store_.size(), 0);
}

TEST_F(StateStoreTest, Remove_NonExistentKey_ReturnsFalse)
{
    EXPECT_FALSE(store_.remove("nonexistent"));
}

TEST_F(StateStoreTest, Size_EmptyStore_ReturnsZero)
{
    EXPECT_EQ(store_.size(), 0);
}

TEST_F(StateStoreTest, Size_AfterOperations_ReturnsCorrectCount)
{
    store_.set("a", "1");
    store_.set("b", "2");
    store_.set("c", "3");
    EXPECT_EQ(store_.size(), 3);

    store_.remove("b");
    EXPECT_EQ(store_.size(), 2);
}

TEST_F(StateStoreTest, Set_EmptyKey_StoresSuccessfully)
{
    store_.set("", "empty_key_value");
    auto result = store_.get("");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "empty_key_value");
}

TEST_F(StateStoreTest, Set_EmptyValue_StoresSuccessfully)
{
    store_.set("key_with_empty", "");
    auto result = store_.get("key_with_empty");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "");
}

TEST_F(StateStoreTest, ConcurrentReads_MultipleThreads_NoDataRace)
{
    store_.set("shared_key", "shared_value");

    std::vector<std::thread> threads;
    std::vector<std::optional<std::string>> results(10);

    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([this, i, &results]() {
            results[i] = store_.get("shared_key");
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    for (const auto& result : results) {
        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(result.value(), "shared_value");
    }
}

TEST_F(StateStoreTest, ConcurrentWrites_MultipleThreads_AllWritesSucceed)
{
    std::vector<std::thread> threads;

    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([this, i]() {
            store_.set("key" + std::to_string(i), "value" + std::to_string(i));
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(store_.size(), 10);
    for (int i = 0; i < 10; ++i) {
        auto result = store_.get("key" + std::to_string(i));
        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(result.value(), "value" + std::to_string(i));
    }
}

}  // namespace state_repo::test
