# State Repository

A C++ key-value store with Unix domain socket communication. Designed for local/trusted use as a demonstration of multi-threaded socket programming.

## Features

- In-memory key-value storage (string keys and values)
- Unix domain socket communication
- Multi-threaded server (one thread per client)
- Thread-safe storage with read-write locking
- Text-based protocol for easy debugging
- Graceful shutdown with signal handling

## Building

```bash
# Configure and build
cmake -B build -S .
cmake --build build

# Run tests
ctest --test-dir build --output-on-failure
```

## Usage

### Starting the Server

```bash
./build/state_server [socket_path]
```

Default socket path: `/tmp/state_repo.sock`

The server handles SIGINT and SIGTERM for graceful shutdown.

### Using the Client CLI

```bash
./build/state_client [socket_path]
```

Interactive commands:

```
> SET mykey myvalue
OK
> GET mykey
VALUE myvalue
> LIST
COUNT 1
mykey
> DELETE mykey
OK
> HELP
> QUIT
```

### Using the Client Library

```cpp
#include "client.hpp"
#include "exceptions.hpp"

int main() {
    state_repo::Client client("/tmp/state_repo.sock");

    try {
        client.connect();

        // Store a value
        client.set("username", "alice");

        // Retrieve a value
        auto value = client.get("username");
        if (value.has_value()) {
            std::cout << "username = " << value.value() << std::endl;
        }

        // List all keys
        auto keys = client.list();
        for (const auto& key : keys) {
            std::cout << key << std::endl;
        }

        // Delete a key
        bool removed = client.remove("username");

        client.disconnect();
    } catch (const state_repo::ConnectionError& e) {
        std::cerr << "Connection failed: " << e.what() << std::endl;
    } catch (const state_repo::ProtocolError& e) {
        std::cerr << "Protocol error: " << e.what() << std::endl;
    }

    return 0;
}
```

## Protocol

Text-based, newline-delimited protocol:

| Command | Request | Success Response | Error Response |
|---------|---------|------------------|----------------|
| SET | `SET <key> <value>\n` | `OK\n` | `ERROR <msg>\n` |
| GET | `GET <key>\n` | `VALUE <value>\n` | `NOT_FOUND\n` |
| LIST | `LIST\n` | `COUNT <n>\n<key1>\n...` | - |
| DELETE | `DELETE <key>\n` | `OK\n` | `NOT_FOUND\n` |

### Constraints

- Keys: 1-256 characters, no whitespace or newlines
- Values: 0-65536 characters, no newlines
- Max concurrent clients: 100

## Project Structure

```
├── include/
│   ├── client.hpp        # Client library
│   ├── exceptions.hpp    # Custom exceptions
│   ├── protocol.hpp      # Protocol parsing
│   ├── server.hpp        # Socket server
│   └── state_store.hpp   # Key-value store
├── src/
│   ├── client.cpp
│   ├── client_main.cpp   # CLI entry point
│   ├── protocol.cpp
│   ├── server.cpp
│   ├── server_main.cpp   # Server entry point
│   └── state_store.cpp
└── tests/
    ├── unit/
    │   ├── test_state_store.cpp
    │   └── test_protocol.cpp
    └── integration/
        └── integration_state_repo.cpp
```

## Testing

```bash
# Run all tests
ctest --test-dir build --output-on-failure

# Run specific test executable
./build/test_state_store
./build/test_protocol
./build/integration_state_repo
```

Test coverage:
- 14 StateStore unit tests (including concurrency)
- 36 Protocol unit tests (parsing, formatting, validation)
- 12 Integration tests (end-to-end scenarios)

## Limitations

- **No persistence**: Data is lost when server stops
- **No authentication**: Intended for local/trusted use only
- **No encryption**: Communication is plaintext
