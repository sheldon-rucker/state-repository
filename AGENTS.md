# Agent Instructions

This file provides guidance for AI agents working on this C++ project.

## Project Overview

This is a C++ application built with CMake. The codebase follows modern C++17 standards.

## Directory Structure

```
├── src/           # Source files (.cpp)
├── include/       # Header files (.hpp)
├── tests/         # Unit tests
├── docs/          # Documentation
└── build/         # Build output (generated)
```

## Build Commands

```bash
# Configure
cmake -B build -S .

# Build
cmake --build build

# Run tests
ctest --test-dir build --output-on-failure

# Clean
rm -rf build
```

## Key Guidelines

1. **Read before modifying** - Always read existing code before making changes
2. **Follow conventions** - See `STYLE.md` for coding standards
3. **Security first** - Review `SECURITY.md` before handling user input
4. **Test your changes** - Add tests for new functionality per `TESTING.md`
5. **Small commits** - Make focused, atomic changes

## Related Documentation

- [CONTRIBUTING.md](./CONTRIBUTING.md) - How to contribute code
- [STYLE.md](./STYLE.md) - C++ coding style guide
- [SECURITY.md](./SECURITY.md) - Security requirements
- [TESTING.md](./TESTING.md) - Testing strategy

## Common Tasks

### Adding a new class
1. Create header in `include/` with `.hpp` extension
2. Create implementation in `src/` with `.cpp` extension
3. Add source file to `CMakeLists.txt`
4. Create corresponding test in `tests/`

### Fixing a bug
1. Write a failing test that reproduces the issue
2. Fix the code
3. Verify the test passes
4. Check no regressions with full test suite

## Do Not

- Commit code that doesn't compile
- Skip tests for new functionality
- Use raw pointers when smart pointers are appropriate
- Ignore compiler warnings
