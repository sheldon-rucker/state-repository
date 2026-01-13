# Security Baseline

## Core Principles

1. **Never trust external input** - Validate all data from users, files, or network
2. **Principle of least privilege** - Request only necessary permissions
3. **Defense in depth** - Multiple layers of security controls
4. **Fail securely** - Errors should not expose sensitive information

## Input Validation

### Required Checks

```cpp
// Always validate string lengths
if (input.length() > MAX_INPUT_LENGTH) {
    throw std::invalid_argument("Input exceeds maximum length");
}

// Validate numeric ranges
if (value < MIN_VALUE || value > MAX_VALUE) {
    throw std::out_of_range("Value outside acceptable range");
}

// Sanitize file paths - prevent directory traversal
if (path.find("..") != std::string::npos) {
    throw std::invalid_argument("Invalid path");
}
```

### Buffer Safety

- Use `std::string` instead of C-style strings
- Use `std::vector` instead of raw arrays
- Use `std::span` (C++20) or bounds-checked access
- Prefer `at()` over `[]` for bounds checking

## Memory Safety

### Required Practices

```cpp
// Use smart pointers
auto ptr = std::make_unique<Resource>();  // Preferred
auto shared = std::make_shared<Resource>();  // When sharing needed

// RAII for resource management
class FileHandle {
public:
    FileHandle(const std::string& path) : file_(std::fopen(path.c_str(), "r")) {}
    ~FileHandle() { if (file_) std::fclose(file_); }
private:
    FILE* file_;
};
```

### Prohibited Patterns

- Raw `new`/`delete` without RAII wrapper
- Manual memory management in business logic
- `reinterpret_cast` without documented justification
- Unchecked pointer arithmetic

## Cryptography

- Use established libraries (OpenSSL, libsodium)
- Never implement custom cryptographic algorithms
- Use secure random number generators (`std::random_device`)
- Store secrets in environment variables, not code

## Error Handling

```cpp
// Good: Generic error message to users
catch (const std::exception& e) {
    log_error(e.what());  // Full details to logs
    return "Operation failed";  // Generic message to user
}

// Bad: Exposing internal details
catch (const std::exception& e) {
    return e.what();  // May leak sensitive info
}
```

## Forbidden Practices

- Hardcoded credentials or API keys
- Disabled compiler security flags
- `system()` calls with user input
- Unencrypted storage of sensitive data
- Logging of passwords or tokens
