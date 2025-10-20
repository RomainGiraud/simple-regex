# Regex State Machine

A C++ implementation of a regular expression engine using finite state machines (FSM). This project demonstrates how to parse and execute regular expressions by converting them into state machines.

## Features

- **State Machine Implementation**: Core FSM with states, transitions, and epsilon transitions
- **Regex Parsing**: Converts regex patterns into executable state machines
- **Pattern Matching**: Execute strings against regex patterns
- **Comprehensive Testing**: Unit tests using Google Test framework
- **Modern C++**: Built with C++23 standards

## Supported Regex Features

Currently supports:
- Basic character matching (`a`, `b`, `c`, etc.)
- Alternation/OR operator (`|`)
- Sequential matching (`abc`)

Example patterns:
- `ab` - matches "ab"
- `| abc abd` - matches either "abc" or "abd"

## Building

This project uses CMake and vcpkg for dependency management.

### Prerequisites

- CMake 3.10 or higher
- C++23 compatible compiler (GCC 11+, Clang 14+, or MSVC 2022)
- vcpkg package manager

### Dependencies

- [fmt](https://github.com/fmtlib/fmt) - Modern C++ formatting library
- [Google Test](https://github.com/google/googletest) - Testing framework

### Build Instructions

1. Clone the repository:
```bash
git clone <repository-url>
cd regex
```

2. Configure and build:
```bash
cmake --preset default
cmake --build build
```

3. Run the demo:
```bash
./build/regex
```

4. Run tests:
```bash
./build/tests
```

## License

This project is open source. See LICENSE file for details.
