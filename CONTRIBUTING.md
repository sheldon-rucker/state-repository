# Contributing Guide

## Getting Started

1. Clone the repository
2. Ensure you have CMake 3.16+ and a C++17 compatible compiler
3. Build the project to verify your environment works

## Development Workflow

### Branch Strategy

- `main` - Stable, production-ready code
- `feature/*` - New features
- `fix/*` - Bug fixes
- `refactor/*` - Code improvements without behavior changes

### Making Changes

1. Create a branch from `main`
2. Make focused, atomic commits
3. Write/update tests as needed
4. Ensure all tests pass
5. Submit for review

### Commit Messages

Use conventional commit format:

```
<type>: <description>

[optional body]
```

Types:
- `feat` - New feature
- `fix` - Bug fix
- `refactor` - Code change that neither fixes a bug nor adds a feature
- `test` - Adding or updating tests
- `docs` - Documentation only changes

Examples:
```
feat: add user authentication module
fix: resolve memory leak in connection pool
refactor: simplify error handling in parser
```

## Code Review Checklist

Before submitting code:

- [ ] Code compiles without warnings (`-Wall -Wextra`)
- [ ] All tests pass
- [ ] New code has test coverage
- [ ] No hardcoded secrets or credentials
- [ ] Memory management is correct (no leaks)
- [ ] Error cases are handled appropriately

## Dependencies

When adding dependencies:

1. Prefer header-only libraries when practical
2. Use CMake's `FetchContent` for external dependencies
3. Document why the dependency is needed
4. Verify the license is compatible
