# C++ Laboratory Works

A collection of C++ laboratory works completed as part of my university studies at the Moscow Aviation Institute (MAI).

This repository contains practical assignments focused on learning modern C++, manual memory management, object-oriented programming, polymorphism, smart pointers, algorithms, data structures, testing, build systems, and software development practices.

## Repository Structure

Each laboratory work is located in a separate directory and contains its own implementation, tests, build configuration, and documentation.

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
├── lab_03/
│   ├── include/
│   ├── src/
│   ├── tests/
│   ├── .clang-format
│   ├── .gitignore
│   ├── CMakeLists.txt
│   └── README.md
│
├── lab_04/
│   ├── src/
│   ├── tests/
│   ├── CMakeLists.txt
│   └── README.md
│
├── lab_05/
│   ├── src/
│   ├── tests/
│   ├── CMakeLists.txt
│   └── README.md
│
├── .gitignore
├── CMakeLists.txt
└── README.md
```

Detailed information about each assignment, its implementation, class contracts, and testing results can be found in the corresponding laboratory directory.

## Laboratory Works

| Lab | Topic | Status |
|:---:|---|:---:|
| [Lab 01](lab_01/) | Dynamic Matrices | ✅ Completed |
| [Lab 02](lab_02/) | Polynomial Class — RAII and Rule of Five | ✅ Completed |
| [Lab 03](lab_03/) | Interval Set — Dynamic Array and Operator Overloading | ✅ Completed |
| [Lab 04](lab_04/) | Electronics — Polymorphism and Inheritance | ✅ Completed |
| [Lab 05](lab_05/) | Binary Search Tree — Smart Pointers and Ownership | ✅ Completed |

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

The laboratory includes **12 GoogleTest unit tests** covering constructors, assignment operators, arithmetic operations, differentiation, and integration.

[View Lab 02](lab_02/)

### Lab 03 — Interval Set

Implementation of an `IntervalSet` class that stores intervals in a dynamically allocated array and automatically merges overlapping or touching intervals.

The laboratory focuses on:

- Object-oriented programming and class encapsulation
- Manual memory management using `new[]` and `delete[]`
- Rule of Five and resource ownership
- Deep copying and move semantics
- Copy-and-swap assignment
- Dynamic array capacity management
- Sorted interval storage
- Automatic merging of overlapping and touching intervals
- Interval insertion, removal, and membership checking
- Operator overloading
- Set operations: union, intersection, and difference
- Unit testing with GoogleTest

The implementation consists of two classes:

- **`Interval`** — represents an interval with validated endpoints.
- **`IntervalSet`** — manages a sorted collection of non-overlapping intervals.

For example, inserting the intervals:

```text
(1, 5)
(8, 12)
(4, 9)
```

produces:

```text
{ (1, 12) }
```

The container maintains a canonical representation by merging intervals whenever they overlap or touch.

The implementation also supports set operations:

| Operator | Operation |
|---|---|
| `+=` | Add an interval |
| `-=` | Remove an interval |
| `\|` | Union |
| `&` | Intersection |
| `-` | Difference |
| `==` | Equality |
| `!=` | Inequality |
| `()` | Membership checking |
| `<<` | Formatted output |

The laboratory includes **21 GoogleTest unit tests** covering interval insertion, merging, removal, set operations, copy and move semantics, and stress testing with 1,000 insertions.

**Note:** Intervals are represented as closed intervals internally. The subtraction operation uses a simplified boundary convention because open and half-open endpoints are not supported.

[View Lab 03](lab_03/)

### Lab 04 — Polymorphism and Inheritance

Implementation of a polymorphic hierarchy of electronic components and a custom container responsible for managing objects of different derived types.

**Variant 20 — Electronics (World F).**

The laboratory focuses on:

- Abstract base classes
- Inheritance and dynamic polymorphism
- Virtual and pure virtual methods
- Virtual destructors
- Runtime type identification using `dynamic_cast`
- Polymorphic collections
- Polymorphic copying using the `clone()` method
- Smart pointers for polymorphic cloning
- Deep copying and move semantics
- Copy-and-swap assignment
- Operator overloading
- Resource ownership and object lifetime management

The implementation consists of five classes:

| Class | Responsibility |
|---|---|
| `Base` | Abstract interface for electronic components |
| `Resistor` | Represents a resistor |
| `Capacitor` | Represents a capacitor |
| `Inductor` | Represents an inductor |
| `Collector` | Owns and manages a polymorphic collection |

The class hierarchy:

```text
              Base (abstract)
              /     |     \
       Resistor Capacitor Inductor

Collector ── owns ──> Base* objects
```

Each electronic component implements its own impedance magnitude calculation:

| Component | Impedance magnitude |
|---|---|
| Resistor | `R` |
| Capacitor | `1 / (ω * C)` |
| Inductor | `ω * L` |

Where `ω = 2πf` is the angular frequency.

Polymorphic copying is implemented through the virtual method:

```cpp
virtual std::unique_ptr<Base> clone() const = 0;
```

This allows the container to create independent copies of objects while preserving their actual derived types and avoiding object slicing.

The laboratory includes **10 GoogleTest unit tests** covering polymorphism, impedance calculations, type-specific methods, stream operators, cloning, container operations, and memory management.

All 10 tests passed successfully. No sanitizer errors or memory leaks were reported in the executed test scenarios.

[View Lab 04](lab_04/)

### Lab 05 — Binary Search Tree and Smart Pointers

Implementation of a binary search tree for storing flight records, using smart pointers for automatic resource management and a polymorphic criterion hierarchy for record selection.

**Variant 11 — Flights.**

The laboratory focuses on:

- Binary search tree implementation
- Automatic memory management using smart pointers
- Exclusive ownership with `std::unique_ptr`
- Shared ownership with `std::shared_ptr`
- Non-owning references with `std::weak_ptr`
- RAII and automatic recursive destruction
- Recursive tree traversal
- Binary search tree insertion, search, and removal
- Polymorphic selection criteria
- Custom dynamic arrays using smart pointers
- Copy and move semantics
- Copy-and-swap assignment
- Object lifetime tracking
- Date and time representation using `std::chrono`
- Memory safety without explicit `new` and `delete` expressions

The implementation consists of seven types:

| Class / Structure | Responsibility |
|---|---|
| `Flight` | Stores flight information |
| `BST::node` | Represents an internal tree node |
| `BST` | Manages the binary search tree |
| `Base` | Abstract interface for selection criteria |
| `FlightCriterion` | Selects flights by destination and departure time |
| `AllCriterion` | Selects all flight records |
| `Container` | Stores a dynamic array of weak references |

Each flight contains a flight number, destination city, departure time, and ticket price.

The departure time is represented using `std::chrono::sys_seconds` and serves as the unique tree key.

The ownership model:

```text
BST
 └── unique_ptr<node>
       ├── unique_ptr<node> left
       ├── unique_ptr<node> right
       └── shared_ptr<Flight>
                     ↑
                     │ non-owning reference
                     │
Container ── unique_ptr<weak_ptr<Flight>[]>
```

Tree nodes are exclusively owned through `std::unique_ptr`. Flight records are managed through `std::shared_ptr`, while search results and selection containers use `std::weak_ptr` to observe records without extending their lifetime.

The criterion hierarchy:

```text
          Base (abstract)
            /         \
FlightCriterion    AllCriterion
```

The tree accepts an abstract criterion through a constant reference and does not depend on specific selection conditions.

The variant-specific criterion selects flights satisfying:

```text
lo <= departure_time < hi
AND
city == target_city
```

Selection is performed during a single inorder traversal, producing records ordered by departure time.

The selection container owns its dynamic array but does not own the flight records. When a flight is removed from the tree and no strong references remain, the corresponding weak references expire automatically.

For example, a selection before removal:

```text
Selection size: 2
SU101 Moscow 2026-12-03 14:00:00 12000
SU103 Moscow 2026-12-03 18:00:00 15000
```

After removing the first flight:

```text
Selection size: 2
expired
SU103 Moscow 2026-12-03 18:00:00 15000
```

The selection size remains unchanged because the container stores references rather than owning the records.

The laboratory includes **14 GoogleTest unit tests** covering tree operations, traversal order, selection criteria, container copying and moving, weak reference expiration, and object lifetime management.

All 14 tests passed successfully with AddressSanitizer and UndefinedBehaviorSanitizer enabled. A separate memory analysis using the macOS `leaks` utility reported:

```text
0 leaks for 0 total leaked bytes.
```

[View Lab 05](lab_05/)

## Technologies

The repository currently uses:

- C++20
- CMake
- GoogleTest
- CTest
- AddressSanitizer
- UndefinedBehaviorSanitizer
- macOS `leaks`
- clang-format
- C++ Standard Library
- `std::chrono`
- `std::unique_ptr`
- `std::shared_ptr`
- `std::weak_ptr`

Additional tools and technologies may be introduced in future laboratory works.

## Build

The repository is organized as a single CMake project.

### Requirements

- A C++20-compatible compiler supporting the configured GCC/Clang flags
- CMake 4.1 or newer
- GoogleTest, automatically fetched if not installed

### Configure

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

### Build

Build all available targets:

```bash
cmake --build build
```

Individual laboratory works are connected to the root CMake project through their own `CMakeLists.txt` files.

To build individual laboratory applications:

```bash
cmake --build build --target lab_04
cmake --build build --target lab_05
```

### Run Applications

Run the Lab 04 demonstration:

```bash
./build/lab_04/lab_04
```

Run the Lab 05 demonstration:

```bash
./build/lab_05/lab_05
```

## Testing

Automated tests are implemented using **GoogleTest** and integrated with **CTest**.

To run all registered tests:

```bash
ctest --test-dir build --output-on-failure
```

### Individual Laboratory Tests

Lab 02:

```bash
cmake --build build --target TESTS
./build/lab_02/TESTS
```

Lab 03:

```bash
cmake --build build --target lab_03_tests
./build/lab_03/lab_03_tests
```

Lab 04:

```bash
cmake --build build --target lab_04_tests
./build/lab_04/lab_04_tests
```

Lab 05:

```bash
cmake --build build --target lab_05_tests
./build/lab_05/lab_05_tests
```

### Test Results

The following table summarizes the recorded testing results for individual laboratory works.

| Laboratory | GoogleTest Unit Tests | Result |
|---|---:|:---:|
| Lab 02 | 12 | Passed |
| Lab 03 | 21 | Passed |
| Lab 04 | 10 | Passed |
| Lab 05 | 14 | Passed |
| **Total** | **57** | **Passed** |

Lab 01 also has a previously verified registered CTest test.

The number of registered CTest tests may differ from the number of individual GoogleTest unit tests, depending on how each test executable is registered.

The latest Lab 05 test run produced the following results:

```text
[==========] 14 tests from 2 test suites ran.
[  PASSED  ] 14 tests.
```

## Sanitizers and Memory Safety

The root CMake configuration enables compiler warnings:

```text
-Wall
-Wextra
-Wpedantic
```

AddressSanitizer and UndefinedBehaviorSanitizer are enabled by default through the `ENABLE_SANITIZERS` CMake option.

```cmake
option(ENABLE_SANITIZERS "Enable sanitizers" ON)

if (ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif ()
```

The project also uses debugging information and preserves frame pointers:

```text
-g
-fno-omit-frame-pointer
```

### Sanitizer-Enabled Build

```bash
cmake -S . -B cmake-build-debug \
    -DCMAKE_BUILD_TYPE=Debug \
    -DENABLE_SANITIZERS=ON

cmake --build cmake-build-debug
```

Run registered tests:

```bash
ctest --test-dir cmake-build-debug --output-on-failure
```

AddressSanitizer and UndefinedBehaviorSanitizer help detect:

- Out-of-bounds memory access
- Use-after-free
- Double deletion
- Invalid memory operations
- Signed integer overflow
- Other supported forms of undefined behavior

### Memory Leak Detection on macOS

A separate build without sanitizer instrumentation is used for memory analysis with the macOS `leaks` utility.

```bash
cmake -S . -B cmake-build-leaks \
    -DCMAKE_BUILD_TYPE=Debug \
    -DENABLE_SANITIZERS=OFF
```

Build the Lab 04 and Lab 05 test executables:

```bash
cmake --build cmake-build-leaks \
    --target lab_04_tests lab_05_tests
```

Check Lab 04:

```bash
leaks --atExit -- ./cmake-build-leaks/lab_04/lab_04_tests
```

Check Lab 05:

```bash
leaks --atExit -- ./cmake-build-leaks/lab_05/lab_05_tests
```

### Memory Analysis Results

| Laboratory | Reported Memory Leaks | Leaked Bytes |
|---|---:|---:|
| Lab 04 | 0 | 0 |
| Lab 05 | 0 | 0 |

No memory leaks were reported in the executed test scenarios.

The `leaks` utility is run separately from AddressSanitizer because the two tools use incompatible memory analysis mechanisms. The macOS reports also indicate restricted access to some process memory contents.

## Code Style

The source code is formatted using `clang-format` to maintain a consistent style across the repository.

To format all C++ source and header files in Lab 05, run:

```bash
find lab_05 -type f \( -name "*.cpp" -o -name "*.h" \) \
    -exec clang-format -style=file -i {} +
```

Laboratory works follow a common project organization with dedicated locations for:

- Source files
- Header files, where applicable
- Unit tests
- Build configuration
- Documentation

## Learning Progression

The laboratory works gradually introduce more advanced C++ concepts.

| Laboratory | Main Concepts |
|---|---|
| Lab 01 | Raw pointers, dynamic allocation, multidimensional arrays |
| Lab 02 | Encapsulation, RAII, Rule of Five |
| Lab 03 | Custom containers, operator overloading, set operations |
| Lab 04 | Inheritance, virtual functions, dynamic polymorphism |
| Lab 05 | Smart pointers, ownership models, binary search trees |

The progression moves from manual memory management toward automatic resource management and more advanced object-oriented design.

## Goals

The main goal of this repository is to document my progress in learning C++ through practical university assignments.

The laboratory works are intended to develop experience with:

- Modern C++ syntax and language features
- Object-oriented programming
- Class design and encapsulation
- Constructors, destructors, and operator overloading
- RAII and resource ownership
- Rule of Five and move semantics
- Pointers and manual memory management
- Smart pointers and automatic resource management
- Inheritance and dynamic polymorphism
- Abstract interfaces and virtual functions
- Polymorphic copying
- Dynamic data structures
- Binary search trees
- Algorithms and data processing
- Modular program organization
- Unit testing
- CMake-based project configuration
- Debugging and memory error detection
- Consistent code style and project structure

As the course progresses, this repository will be expanded with new laboratory works and more advanced C++ concepts.