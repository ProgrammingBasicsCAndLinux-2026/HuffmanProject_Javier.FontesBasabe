# Project Requirements and Dependencies

This document describes the environment, dependencies, and testing libraries used in the Huffman archiver project.

## Build Requirements

To build and compile the project, the following tools are required:

- **C Compiler**: GCC or Clang with C11 standard support (`-std=c11`).
- **Make**: GNU Make utility for automating builds.
- **Valgrind**: Memory debugging tool used to verify that no memory leaks or invalid memory accesses occur during runtime and testing.

### Installation on Ubuntu / Debian:

```bash
sudo apt-get update
sudo apt-get install -y build-essential gcc make valgrind
```

---

## Unit Testing Framework

As required by the specification, the project includes automated unit tests.

### Library Information:
- **Framework**: [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity)
- **Version**: Embedded source version (ThrowTheSwitch / Unity).

### Installation and Usage:
Unity is an embedded, lightweight unit testing framework written in pure C.
It does not require any external package managers or shared system libraries.

The framework source files are embedded directly within the project structure:
- **Headers**: Located in `tests/include/` (`unity.h` and `unity_internals.h`).
- **Source**: Located in `tests/src/` (`unity.c`).

### Running Tests:
All unit and automated integration tests are compiled and executed using the standard `make` target:

```bash
make test
```

This target runs all test cases under `valgrind` with strict leak-checking flags enabled (`--leak-check=full --error-exitcode=1`).
```