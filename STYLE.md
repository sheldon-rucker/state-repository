# C++ Style Guide

## General

- C++17 standard minimum
- Maximum line length: 100 characters
- Use spaces, not tabs (4 spaces per indent)
- UTF-8 encoding for all files

## Naming Conventions

| Element | Style | Example |
|---------|-------|---------|
| Classes/Structs | PascalCase | `UserManager` |
| Functions/Methods | camelCase | `getUserById()` |
| Variables | snake_case | `user_count` |
| Constants | UPPER_SNAKE | `MAX_CONNECTIONS` |
| Namespaces | lowercase | `network` |
| Files | snake_case | `user_manager.cpp` |
| Header guards | UPPER_SNAKE | `USER_MANAGER_HPP` |

## File Organization

### Header Files (.hpp)

```cpp
#ifndef PROJECT_MODULE_NAME_HPP
#define PROJECT_MODULE_NAME_HPP

#include <standard_library>

#include "project/headers.hpp"

namespace project {

class ClassName {
public:
    // Public interface first

protected:
    // Protected members

private:
    // Private members last
};

}  // namespace project

#endif  // PROJECT_MODULE_NAME_HPP
```

### Source Files (.cpp)

```cpp
#include "project/module_name.hpp"

#include <standard_library>

#include "other/dependencies.hpp"

namespace project {

// Implementation

}  // namespace project
```

## Formatting

### Braces

```cpp
// Functions: brace on new line
void function()
{
    // body
}

// Control structures: brace on same line
if (condition) {
    // body
} else {
    // body
}

for (auto& item : collection) {
    // body
}
```

### Pointers and References

```cpp
int* ptr;       // Asterisk with type
int& ref = x;   // Ampersand with type
```

### Modern C++ Preferences

```cpp
// Use auto when type is obvious
auto result = std::make_unique<Widget>();

// Use range-based for loops
for (const auto& item : items) {
    process(item);
}

// Use nullptr, not NULL or 0
Widget* ptr = nullptr;

// Use enum class, not plain enum
enum class Status { Ok, Error, Pending };

// Use using, not typedef
using StringList = std::vector<std::string>;
```

## Documentation

```cpp
/// Brief description of the function.
///
/// @param name Description of parameter
/// @return Description of return value
/// @throws ExceptionType When this condition occurs
std::string processData(const std::string& name);
```

## Includes Order

1. Corresponding header (for .cpp files)
2. C system headers
3. C++ standard library
4. External library headers
5. Project headers

Separate each group with a blank line.
