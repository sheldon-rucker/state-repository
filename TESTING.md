# Testing Strategy

## Framework

This project uses [Google Test](https://github.com/google/googletest) (gtest) for unit testing.

## Test Structure

```
tests/
├── unit/              # Unit tests (isolated component tests)
├── integration/       # Integration tests (component interaction)
└── fixtures/          # Shared test data and utilities
```

## Running Tests

```bash
# Run all tests
ctest --test-dir build --output-on-failure

# Run specific test
./build/tests/test_module_name

# Run with verbose output
ctest --test-dir build -V

# Run tests matching pattern
ctest --test-dir build -R "UserManager"
```

## Writing Tests

### Test File Naming

- Unit test: `test_<module_name>.cpp`
- Integration test: `integration_<feature>.cpp`

### Test Structure

```cpp
#include <gtest/gtest.h>

#include "project/module.hpp"

namespace project::test {

class ModuleTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize test fixtures
    }

    void TearDown() override {
        // Cleanup
    }

    // Helper methods and test data
};

TEST_F(ModuleTest, MethodName_Condition_ExpectedBehavior) {
    // Arrange
    auto input = createTestInput();

    // Act
    auto result = module_.process(input);

    // Assert
    EXPECT_EQ(result, expected_value);
}

}  // namespace project::test
```

### Naming Convention

Test names follow: `MethodName_Condition_ExpectedBehavior`

Examples:
- `Parse_ValidJson_ReturnsObject`
- `Connect_InvalidHost_ThrowsException`
- `Calculate_NegativeInput_ReturnsZero`

## Test Categories

### Unit Tests

- Test single class/function in isolation
- Mock external dependencies
- Fast execution (< 100ms per test)
- No file system, network, or database access

### Integration Tests

- Test component interactions
- May use real dependencies
- Slower execution acceptable
- Marked with `INTEGRATION` in test name

## Coverage Requirements

- New code: minimum 80% line coverage
- Critical paths: 100% coverage
- Bug fixes: must include regression test

## Test Assertions

```cpp
// Equality
EXPECT_EQ(actual, expected);
EXPECT_NE(actual, not_expected);

// Boolean
EXPECT_TRUE(condition);
EXPECT_FALSE(condition);

// Floating point
EXPECT_NEAR(actual, expected, tolerance);

// Exceptions
EXPECT_THROW(statement, ExceptionType);
EXPECT_NO_THROW(statement);

// String matching
EXPECT_THAT(str, ::testing::HasSubstr("expected"));
```

## Mocking

Use Google Mock for creating test doubles:

```cpp
class MockDatabase : public IDatabase {
public:
    MOCK_METHOD(User, getUser, (int id), (override));
    MOCK_METHOD(bool, saveUser, (const User& user), (override));
};

TEST_F(UserServiceTest, GetUser_ValidId_ReturnsUser) {
    MockDatabase mock_db;
    EXPECT_CALL(mock_db, getUser(42))
        .WillOnce(Return(User{"John", 42}));

    UserService service(&mock_db);
    auto user = service.getUser(42);

    EXPECT_EQ(user.name, "John");
}
```
