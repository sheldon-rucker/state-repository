#include <gtest/gtest.h>

#include <chrono>
#include <thread>
#include <vector>

#include "client.hpp"
#include "exceptions.hpp"
#include "server.hpp"
#include "state_store.hpp"

namespace state_repo::test {

class IntegrationTest : public ::testing::Test {
protected:
    static constexpr const char* TEST_SOCKET = "/tmp/state_repo_test.sock";

    void SetUp() override
    {
        // Clean up any leftover socket file
        unlink(TEST_SOCKET);
    }

    void TearDown() override
    {
        // Clean up socket file
        unlink(TEST_SOCKET);
    }

    /// Helper to start server in background thread
    void startServer(Server& server)
    {
        server_thread_ = std::thread([&server]() {
            server.start();
        });

        // Wait for server to be ready
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    /// Helper to stop server and wait for thread
    void stopServer(Server& server)
    {
        server.stop();
        if (server_thread_.joinable()) {
            server_thread_.join();
        }
    }

    std::thread server_thread_;
};

TEST_F(IntegrationTest, SetAndGet_SingleClient_ReturnsStoredValue)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    client.set("test_key", "test_value");
    auto result = client.get("test_key");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "test_value");

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, Get_NonExistentKey_ReturnsNullopt)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    auto result = client.get("nonexistent");

    EXPECT_FALSE(result.has_value());

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, List_AfterMultipleSets_ReturnsAllKeys)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    client.set("key1", "value1");
    client.set("key2", "value2");
    client.set("key3", "value3");

    auto keys = client.list();

    EXPECT_EQ(keys.size(), 3);

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, Delete_ExistingKey_RemovesKey)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    client.set("to_delete", "value");
    EXPECT_TRUE(client.remove("to_delete"));

    auto result = client.get("to_delete");
    EXPECT_FALSE(result.has_value());

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, Delete_NonExistentKey_ReturnsFalse)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    EXPECT_FALSE(client.remove("nonexistent"));

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, MultipleClients_ConcurrentAccess_AllOperationsSucceed)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    constexpr int NUM_CLIENTS = 5;
    constexpr int OPS_PER_CLIENT = 10;

    std::vector<std::thread> client_threads;
    std::atomic<int> success_count{0};

    for (int i = 0; i < NUM_CLIENTS; ++i) {
        client_threads.emplace_back([i, &success_count]() {
            try {
                Client client(TEST_SOCKET);
                client.connect();

                for (int j = 0; j < OPS_PER_CLIENT; ++j) {
                    std::string key = "client" + std::to_string(i) + "_key" + std::to_string(j);
                    std::string value = "value" + std::to_string(j);

                    client.set(key, value);
                    auto result = client.get(key);

                    if (result.has_value() && result.value() == value) {
                        ++success_count;
                    }
                }

                client.disconnect();
            } catch (const std::exception& e) {
                // Test will fail if success_count is wrong
            }
        });
    }

    for (auto& t : client_threads) {
        t.join();
    }

    EXPECT_EQ(success_count.load(), NUM_CLIENTS * OPS_PER_CLIENT);

    stopServer(server);
}

TEST_F(IntegrationTest, SetWithSpaces_ValuePreserved)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    std::string value_with_spaces = "hello world with multiple spaces";
    client.set("spaced_key", value_with_spaces);
    auto result = client.get("spaced_key");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), value_with_spaces);

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, UpdateExistingKey_NewValueReturned)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    client.set("key", "original");
    client.set("key", "updated");

    auto result = client.get("key");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), "updated");

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, EmptyValue_StoredCorrectly)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    // Note: The protocol requires a value for SET, so empty string won't work
    // through the client. Testing with a single space character.
    client.set("empty_value_key", " ");
    auto result = client.get("empty_value_key");

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), " ");

    client.disconnect();
    stopServer(server);
}

TEST_F(IntegrationTest, Client_ConnectToNonexistentServer_ThrowsConnectionError)
{
    Client client("/tmp/nonexistent_socket_12345.sock");

    EXPECT_THROW(client.connect(), ConnectionError);
}

TEST_F(IntegrationTest, SequentialConnections_AllSucceed)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    // First client
    {
        Client client1(TEST_SOCKET);
        client1.connect();
        client1.set("key1", "value1");
        client1.disconnect();
    }

    // Second client
    {
        Client client2(TEST_SOCKET);
        client2.connect();
        auto result = client2.get("key1");
        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(result.value(), "value1");
        client2.disconnect();
    }

    stopServer(server);
}

TEST_F(IntegrationTest, List_EmptyStore_ReturnsEmptyVector)
{
    StateStore store;
    Server server(TEST_SOCKET, store);
    startServer(server);

    Client client(TEST_SOCKET);
    client.connect();

    auto keys = client.list();
    EXPECT_TRUE(keys.empty());

    client.disconnect();
    stopServer(server);
}

}  // namespace state_repo::test
