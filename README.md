# C++ Laboratory Works

A collection of C++ laboratory works completed as part of my university studies at the Moscow Aviation Institute (MAI).

This repository contains practical assignments focused on learning modern C++, manual memory management, object-oriented programming, algorithms, data structures, testing, build systems, and software development practices.

## Repository Structure

Each laboratory work is located in a separate directory and contains its own source code, headers, tests, build configuration, and documentation.

```text
Labs/
├── lab_01/
│   ├── include/
│   ├── src/
│   ├── test/
│   ├── CMakeLists.txt
│   └── README.md
│
├── lab_02/
│   ├── include/
│   ├── src/
│   ├── tests/
│   ├── CMakeLists.txt
│   └── README.md
│
├── .gitignore
├── CMakeLists.txt
└── README.md
```

Detailed information about each assignment, its implementation, and conclusions can be found in the corresponding laboratory directory.

## Laboratory Works

| Lab | Topic | Status |
|:---:|---|:---:|
| [Lab 01](lab_01/) | Dynamic Matrices | ✅ Completed |
| [Lab 02](lab_02/) | Polynomial Class — RAII and Rule of Five | ✅ Completed |
| Lab 03 | Coming soon | ⏳ Planned |

The table will be updated as new laboratory works are completed.

### Lab 01 — Dynamic Matrices

Implementation of a console application for working with dynamically allocated integer matrices.

The laboratory focuses on:

- Manual memory allocation and deallocation using `new[]` and `delete[]`
- Dynamic creation and deletion of matrices
- Matrix initialization and element modification
- Row and column operations
- Managing multiple matrices
- Dynamic expansion of the matrix collection

[View Lab 01](lab_01/)

### Lab 02 — Polynomial Class

Implementation of a `Polynomial` class with manually managed dynamic memory.

The laboratory focuses on:

- Object-oriented programming in C++
- Resource Acquisition Is Initialization (RAII)
- Rule of Five
- Deep copying and move semantics
- Copy and move assignment operators
- Dynamic memory management using `new[]` and `delete[]`
- Polynomial addition and multiplication
- Polynomial evaluation and formatted output
- Polynomial differentiation and integration
- Unit testing with GoogleTest

The class stores polynomial coefficients in a dynamically allocated array and supports arithmetic operations on polynomials of different degrees.

The laboratory includes **12 Google Tests** covering constructors, assignment operators, arithmetic operations, differentiation, and integration.

[View Lab 02](lab_02/)

## Technologies

The repository currently uses:

- C++20
- CMake
- GoogleTest
- CTest
- AddressSanitizer
- UndefinedBehaviorSanitizer
- clang-format

Additional tools and technologies may be introduced in future laboratory works.

## Build

The repository is organized as a single CMake project.

### Requirements

- A C++20-compatible compiler
- CMake 4.1 or newer
- GoogleTest (automatically fetched if not installed)

### Configure

From the repository root:

```bash
cmake -S . -B build
```

### Build

Build all available targets:

```bash
cmake --build build
```

Individual laboratory works are connected to the root CMake project through their own `CMakeLists.txt` files.

## Testing

Automated tests are implemented using **GoogleTest** and integrated with **CTest**.

To run all registered tests:

```bash
ctest --test-dir build --output-on-failure
```

To build and run the Lab 02 tests separately:

```bash
cmake --build build --target TESTS
./build/lab_02/TESTS
```

AddressSanitizer and UndefinedBehaviorSanitizer are used to help detect memory-related errors and undefined behavior during development and testing.

## Code Style

The source code is formatted using `clang-format` to maintain a consistent style across the repository.

Laboratory works follow a common project structure with separate directories for:

- Header files
- Source files
- Unit tests
- Build configuration
- Documentation

## Goals

The main goal of this repository is to document my progress in learning C++ through practical university assignments.

The laboratory works are intended to develop experience with:

- C++ syntax and language features
- Object-oriented programming
- Constructors, destructors, and operator overloading
- RAII and resource ownership
- Rule of Five and move semantics
- Pointers and manual memory management
- Dynamic data structures
- Algorithms and data processing
- Modular program organization
- Unit testing
- CMake-based project configuration
- Debugging and memory error detection
- Consistent code style and project structure

As the course progresses, this repository will be expanded with new laboratory works and more advanced C++ concepts.