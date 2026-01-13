# State Repository Implementation Plan

## Original Request

Implement a C++ state repository system for storing and retrieving string key-value pairs via Unix domain sockets. This is intended for local/trusted use as a demonstration of multi-threaded socket programming.

## Overview

Implement a C++ state repository system with:
- A **server** that holds string key-value pairs in memory (non-persistent)
- **Clients** that connect via Unix domain sockets
- **Operations**: SET, GET, LIST, DELETE
- Multi-threaded server supporting concurrent clients
- Text-based protocol for easy debugging
- All code in `namespace state_repo`

## Architecture

```
┌─────────────┐     Unix Socket     ┌─────────────────┐
│   Client    │◄──────────────────►│     Server      │
└─────────────┘                     │  ┌───────────┐  │
                                    │  │StateStore │  │
┌─────────────┐     Unix Socket     │  │ (mutex)   │  │
│   Client    │◄──────────────────►│  └───────────┘  │
└─────────────┘                     └─────────────────┘
```

## Protocol Design

Text-based, newline-delimited protocol:

| Command | Request Format | Response Format |
|---------|---------------|-----------------|
| SET | `SET <key> <value>\n` | `OK\n` or `ERROR <msg>\n` |
| GET | `GET <key>\n` | `VALUE <value>\n` or `NOT_FOUND\n` |
| LIST | `LIST\n` | `COUNT <n>\n<key1>\n<key2>\n...` |
| DELETE | `DELETE <key>\n` | `OK\n` or `NOT_FOUND\n` |

### Input Validation Requirements

Per SECURITY.md, all external input must be validated:

```cpp
// Constants defined in include/protocol.hpp
constexpr size_t MAX_KEY_LENGTH = 256;
constexpr size_t MAX_VALUE_LENGTH = 65536;  // 64KB
constexpr size_t MAX_LINE_LENGTH = MAX_KEY_LENGTH + MAX_VALUE_LENGTH + 16;
constexpr size_t MAX_CONCURRENT_CLIENTS = 100;
```

**Validation Rules:**
- Keys: 1-256 characters, no whitespace or newlines allowed
- Values: 0-65536 characters, newlines not allowed (would break protocol)
- Reject oversized inputs with `ERROR key_too_long\n` or `ERROR value_too_long\n`
- Reject malformed commands with `ERROR invalid_command\n`
- Close connection on protocol violations (e.g., lines exceeding MAX_LINE_LENGTH)

## Exception Types

Define in `include/exceptions.hpp`:

```cpp
namespace state_repo {

class StateRepoError : public std::runtime_error {
    using std::runtime_error::runtime_error;
};

class ConnectionError : public StateRepoError {
    using StateRepoError::StateRepoError;
};

class ProtocolError : public StateRepoError {
    using StateRepoError::StateRepoError;
};

}  // namespace state_repo
```

## Files to Create

### Headers (`include/`)

1. **`exceptions.hpp`** - Custom exception types
   - `StateRepoError` base class
   - `ConnectionError` for socket failures
   - `ProtocolError` for malformed responses

2. **`state_store.hpp`** - Thread-safe key-value store
   - `StateStore` class with mutex-protected `std::unordered_map`
   - Methods: `set()`, `get()`, `list()`, `remove()`, `size()`
   - All methods documented with `///` comments

3. **`protocol.hpp`** - Protocol parsing and formatting
   - Validation constants (`MAX_KEY_LENGTH`, etc.)
   - `Command` enum class (SET, GET, LIST, DELETE, UNKNOWN)
   - `Request` struct with command type and arguments
   - `parseRequest()` and `formatResponse()` functions
   - Input validation in parsing functions

4. **`server.hpp`** - Unix socket server
   - `Server` class managing socket lifecycle
   - Constructor takes socket path and StateStore reference
   - `start()` - begins listening, `stop()` - graceful shutdown
   - Signal handler for SIGINT/SIGTERM to clean up socket file
   - Enforces `MAX_CONCURRENT_CLIENTS` limit

5. **`client.hpp`** - Client library
   - `Client` class for connecting to server
   - Methods: `connect()`, `disconnect()`, `set()`, `get()`, `list()`, `remove()`
   - Throws `ConnectionError` on socket failures
   - Throws `ProtocolError` on malformed server responses

### Sources (`src/`)

1. **`state_store.cpp`** - StateStore implementation
2. **`protocol.cpp`** - Protocol implementation with validation
3. **`server.cpp`** - Server implementation with thread handling
4. **`client.cpp`** - Client implementation
5. **`server_main.cpp`** - Server executable entry point
6. **`client_main.cpp`** - Interactive client CLI entry point

### Tests (`tests/`)

Per TESTING.md, tests are organized in subdirectories:

```
tests/
├── unit/
│   ├── test_state_store.cpp
│   └── test_protocol.cpp
├── integration/
│   └── integration_state_repo.cpp
└── fixtures/
    └── (empty for now)
```

**Example Test Names** (following `MethodName_Condition_ExpectedBehavior`):
- `Set_ValidKeyValue_StoresAndReturnsOk`
- `Get_ExistingKey_ReturnsValue`
- `Get_NonExistentKey_ReturnsNotFound`
- `Parse_ValidSetCommand_ReturnsSetRequest`
- `Parse_OversizedKey_ReturnsError`
- `Parse_MalformedCommand_ReturnsUnknown`

## Implementation Steps

### Step 1: Exceptions & StateStore (Core)
- [x] Create `include/exceptions.hpp` with custom exception types
- [x] Create `include/state_store.hpp` with thread-safe store class in `namespace state_repo`
- [x] Create `src/state_store.cpp` implementation
- [x] Create `tests/unit/test_state_store.cpp` with unit tests

### Step 2: Protocol Layer
- [x] Create `include/protocol.hpp` with validation constants and command parsing
- [x] Create `src/protocol.cpp` implementation with input validation
- [x] Create `tests/unit/test_protocol.cpp` with unit tests including edge cases

### Step 3: Server
- [x] Create `include/server.hpp` with socket server class
- [x] Create `src/server.cpp` with multi-threaded client handling
- [x] Add signal handler for graceful shutdown and socket cleanup
- [x] Create `src/server_main.cpp` executable

### Step 4: Client Library & CLI
- [x] Create `include/client.hpp` with client class
- [x] Create `src/client.cpp` implementation
- [x] Create `src/client_main.cpp` interactive CLI

### Step 5: Integration Tests
- [x] Create `tests/integration/integration_state_repo.cpp`
- [x] Test full request/response cycle
- [x] Test concurrent client scenarios
- [x] Test error handling paths

### Step 6: Update Build System
- [x] Update `CMakeLists.txt` with new targets:
  - [x] `state_repo_lib` - shared library
  - [x] `state_server` - server executable
  - [x] `state_client` - client executable
  - [x] `test_state_store` - unit test target
  - [x] `test_protocol` - unit test target
  - [x] `integration_state_repo` - integration test target

## Key Design Decisions

1. **Namespace**: All code in `namespace state_repo`
2. **Thread Safety**: `StateStore` uses `std::shared_mutex` for read-write locking
3. **Socket Path**: Default `/tmp/state_repo.sock`, configurable
4. **Client Handler**: One thread per connected client, max 100 concurrent
5. **Error Handling**: Custom exceptions for client-side errors, text error responses for protocol errors
6. **Persistence**: None - state is in-memory only, lost on server restart
7. **Authentication**: None - intended for local/trusted use only
8. **Socket Cleanup**: Signal handlers ensure socket file is removed on shutdown

## Verification

1. Build the project:
   ```bash
   ./build_and_test.sh
   ```

2. Start the server:
   ```bash
   ./build/state_server /tmp/state_repo.sock
   ```

3. Run the client:
   ```bash
   ./build/state_client /tmp/state_repo.sock
   > SET foo bar
   OK
   > GET foo
   VALUE bar
   > LIST
   COUNT 1
   foo
   > DELETE foo
   OK
   ```

4. Test input validation:
   ```bash
   ./build/state_client /tmp/state_repo.sock
   > SET  value_without_key
   ERROR invalid_command
   > GET
   ERROR invalid_command
   ```

5. Run all tests:
   ```bash
   cd build && ctest --output-on-failure
   ```

6. Test graceful shutdown:
   ```bash
   # In one terminal
   ./build/state_server /tmp/state_repo.sock
   # In another terminal
   kill -SIGINT $(pgrep state_server)
   # Verify socket file is cleaned up
   ls /tmp/state_repo.sock  # Should not exist
   ```
