# Lab 02 — Polynomial Class

Second laboratory assignment for the Object-Oriented Programming course at the Moscow Aviation Institute (MAI).

This project implements a `Polynomial` class in C++20 with manual dynamic memory management, following the principles of Resource Acquisition Is Initialization (RAII) and the Rule of Five.

The class represents a polynomial of one variable with real-valued coefficients and supports basic arithmetic operations, polynomial evaluation, differentiation, and integration.

## Assignment

- **Course:** Object-Oriented Programming
- **Laboratory work:** No. 2 — Manual Memory Management, RAII, and the Rule of Five
- **Family:** B — Polynomial
- **Variant:** 8 — Derivative and Integral
- **Language:** C++20
- **Build system:** CMake
- **Testing framework:** Google Test

## Features

The `Polynomial` class provides:

- Construction of empty and initialized polynomials
- Deep copying of polynomial objects
- Move semantics for efficient resource transfer
- Copy and move assignment
- Automatic dynamic memory cleanup
- Polynomial addition
- Polynomial multiplication
- Polynomial evaluation at a given point
- Polynomial differentiation
- Indefinite polynomial integration
- Polynomial output to a stream
- Removal of trailing zero coefficients

All polynomial coefficients are stored in a dynamically allocated array.

## Polynomial Representation

A polynomial is represented as:

$begin:math:display$
P\(x\) \= a\_0 \+ a\_1x \+ a\_2x\^2 \+ \\dots \+ a\_nx\^n
$end:math:display$

The coefficients are stored in a dynamically allocated array:

```cpp
double* coeff;
int degree;
```

The array index corresponds to the power of `x`.

For example, the polynomial

$begin:math:display$
P\(x\) \= 1 \+ 2x \+ 3x\^2
$end:math:display$

is represented by:

```cpp
double coefficients[] = {1, 2, 3};

Polynomial p(coefficients, 2);
```

The zero polynomial is represented by:

```cpp
coeff = nullptr;
degree = -1;
```

The private `trim()` method removes trailing zero coefficients logically and normalizes the polynomial degree.

## Memory Management

The class uses manual memory management with `new[]` and `delete[]`.

Standard dynamic containers and smart pointers are not used for storing polynomial coefficients.

### RAII

The class follows the RAII principle:

- Constructors initialize the object's resources.
- The destructor releases dynamically allocated memory.
- Each polynomial object manages its own coefficient array.

### Rule of Five

The following special member functions are implemented:

| Function | Purpose |
|---|---|
| Destructor | Releases allocated memory |
| Copy constructor | Creates a deep copy |
| Move constructor | Transfers ownership of the coefficient array |
| Copy assignment operator | Replaces the polynomial with an independent copy |
| Move assignment operator | Transfers ownership from another polynomial |

Copy assignment allocates a new coefficient array before releasing the previous one.

Move operations transfer ownership without copying the coefficient array.

Moved-from objects are reset to the zero-polynomial state.

## Supported Operations

### Addition

The `add()` method adds another polynomial to the current object.

For example:

$begin:math:display$
\(1 \+ 2x\) \+ \(x \+ x\^2\) \= 1 \+ 3x \+ x\^2
$end:math:display$

```cpp
double a[] = {1, 2};
double b[] = {0, 1, 1};

Polynomial p(a, 1);
Polynomial q(b, 2);

p.add(q);
```

### Multiplication

The `mul()` method multiplies the current polynomial by another polynomial using coefficient convolution.

For example:

$begin:math:display$
\(1 \+ 2x\)\(x \+ x\^2\) \= x \+ 3x\^2 \+ 2x\^3
$end:math:display$

```cpp
double a[] = {1, 2};
double b[] = {0, 1, 1};

Polynomial p(a, 1);
Polynomial q(b, 2);

p.mul(q);
```

### Evaluation

The `evaluate()` method calculates the polynomial value at a given point.

For example:

$begin:math:display$
P\(x\) \= 1 \+ 2x \+ 3x\^2
$end:math:display$

$begin:math:display$
P\(2\) \= 1 \+ 4 \+ 12 \= 17
$end:math:display$

```cpp
double coefficients[] = {1, 2, 3};

Polynomial p(coefficients, 2);

std::cout << p.evaluate(2);
```

Output:

```text
17
```

### Derivative

The `derivative()` method returns a new polynomial representing the derivative of the original polynomial.

For a polynomial

$begin:math:display$
P\(x\) \= \\sum\_\{i\=0\}\^\{n\} a\_i x\^i
$end:math:display$

its derivative is

$begin:math:display$
P\'\(x\) \= \\sum\_\{i\=1\}\^\{n\} i a\_i x\^\{i\-1\}
$end:math:display$

For example:

$begin:math:display$
P\(x\) \= 1 \+ 2x \+ 3x\^2
$end:math:display$

$begin:math:display$
P\'\(x\) \= 2 \+ 6x
$end:math:display$

```cpp
Polynomial result = p.derivative();
```

### Integral

The `integral()` method returns a new polynomial representing an antiderivative of the original polynomial.

The integration constant is set to zero.

For a polynomial

$begin:math:display$
P\(x\) \= \\sum\_\{i\=0\}\^\{n\} a\_i x\^i
$end:math:display$

its antiderivative is

$begin:math:display$
F\(x\) \= \\sum\_\{i\=0\}\^\{n\} \\frac\{a\_i\}\{i\+1\}x\^\{i\+1\}
$end:math:display$

For example:

$begin:math:display$
P\(x\) \= 1 \+ 2x \+ 3x\^2
$end:math:display$

$begin:math:display$
F\(x\) \= x \+ x\^2 \+ x\^3
$end:math:display$

```cpp
Polynomial result = p.integral();
```

## Project Structure

```text
lab_02/
├── include/
│   └── Polynomial.h
├── src/
│   ├── Constructor.cpp
│   ├── Rule_of_five_operations.cpp
│   ├── Basic_methods.cpp
│   ├── Derivative_integral.cpp
│   └── Trim.cpp
├── tests/
│   ├── polynomial_constructors_test.cpp
│   ├── polynomial_assignment_test.cpp
│   └── polynomial_operations_test.cpp
├── CMakeLists.txt
└── README.md
```

## Building the Project

The laboratory is part of the main `Labs` repository.

### Requirements

- C++20-compatible compiler
- CMake 4.1 or newer (as configured in the root project)
- Google Test

Google Test is discovered through CMake or downloaded automatically using `FetchContent`.

### Build

Run the following commands from the repository root:

```bash
cmake -S . -B build
cmake --build build --target TESTS
```

### Run Tests

Execute the Google Test binary:

```bash
./build/lab_02/TESTS
```

Alternatively, use CTest:

```bash
ctest --test-dir build -R PolynomialTests --output-on-failure
```

## Unit Testing

The project uses Google Test to verify the correctness of the `Polynomial` class.

The test suite contains **12 tests organized into 3 test suites**.

### PolynomialConstructors

- `DefaultConstructor`
- `CoefficientsConstructor`
- `CopyConstructor`
- `MoveConstructor`

### PolynomialAssignment

- `CopyAssignment`
- `MoveAssignment`
- `SelfAssignment`
- `EmptyPolynomialAssignment`

### PolynomialOperations

- `Addition`
- `Multiplication`
- `EvaluationAndPrinting`
- `DerivativeAndIntegral`

The tests verify:

- Polynomial construction and evaluation
- Deep-copy independence
- Move semantics
- Copy and move assignment
- Self-assignment
- Operations involving empty polynomials
- Polynomial arithmetic
- Stream output
- Differentiation and integration
- Differentiation of an antiderivative

### Test Results

All 12 tests passed during the latest test run.

```text
[==========] Running 12 tests from 3 test suites.
[==========] 12 tests from 3 test suites ran.
[  PASSED  ] 12 tests.
```

## Memory Safety

The project is configured with AddressSanitizer and UndefinedBehaviorSanitizer to help detect:

- Invalid memory accesses
- Use-after-free errors
- Buffer overflows
- Undefined behavior

The latest test run completed successfully with sanitizers enabled.

## Technologies

- C++20
- CMake
- Google Test
- AddressSanitizer
- UndefinedBehaviorSanitizer

## Conclusion

This laboratory demonstrates manual resource management in C++ through the implementation of a polynomial class.

The project covers object construction and destruction, deep copying, move semantics, dynamic memory allocation, polynomial arithmetic, differentiation, integration, and automated unit testing.