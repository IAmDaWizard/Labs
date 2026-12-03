# Lab 04 — Polymorphism and Inheritance

## Overview

Object-Oriented Programming, Moscow Aviation Institute (MAI), Department 806.

**Variant 20 — Electronics (World F).** The assignment is to implement a hierarchy of electronic components and a container that owns objects of different derived types. The individual task is polymorphic copying through `std::unique_ptr<Base> clone() const`.

The project uses C++20, CMake and Google Test.

## 1. Project Structure

```text
lab_04/
├── src/
│   ├── Interface.cpp
│   ├── Resistor.cpp
│   ├── Capacitor.cpp
│   ├── Inductor.cpp
│   ├── Collector.cpp
│   └── main.cpp
├── tests/
│   └── Collector_test.cpp
├── CMakeLists.txt
└── README.md
```

## 2. Class Contract

```text
              Base (abstract)
              /     |     \
       Resistor Capacitor Inductor

Collector ── owns ──> Base* objects
```

All components use the same frequency `f`, measured in Hz. The default frequency is 50 Hz; another positive finite value can be set before the demonstration.

The angular frequency is `ω = 2πf`.

| Class | Fields | Metric (Ω) | Specific method |
|---|---|---|---|
| `Resistor` | `R`, `tol` | `R` | `tolerance()` |
| `Capacitor` | `C`, `polar` | `1 / (ω * C)` | `isElectrolytic()` |
| `Inductor` | `L`, `air_core` | `ω * L` | `isAirCore()` |

### 2.1 Base Class

| Method | Purpose |
|---|---|
| `virtual ~Base()` | Destruction through a base pointer |
| `metric() const` | Returns the impedance magnitude |
| `clone() const` | Creates an independent copy of the actual derived object |
| `print(std::ostream&) const` | Writes component information |
| `read(std::istream&)` | Reads component fields |
| `get_frequency()` | Returns the shared frequency |
| `set_frequency(double)` | Updates the shared frequency |
| `operator double() const` | Explicit conversion to the metric |
| `operator==(const Base&) const` | Compares metrics with tolerance `1e-6` |

`metric()`, `clone()`, `print()` and `read()` are pure virtual. Their implementations depend on the actual component type. The stream operators are defined once in `Base` and delegate to `print()` and `read()`.

The destructor is virtual because `Collector` deletes derived objects through `Base*` pointers.

Methods that do not modify the object are `const`. The `read()` method is not `const` because it updates component fields. Frequency accessors are static because frequency is shared by all components.

### 2.2 Component Classes

| Class | Valid field values | Default values |
|---|---|---|
| `Resistor` | `R >= 0`, `0 <= tol <= 100` | `R = 0`, `tol = 0` |
| `Capacitor` | `C > 0`, boolean `polar` | `C = 1e-6`, `polar = true` |
| `Inductor` | `L > 0`, boolean `air_core` | `L = 1e-3`, `air_core = true` |

Invalid numeric constructor arguments leave the corresponding default values unchanged. During input, invalid numeric values do not replace existing valid fields. A failed stream extraction prevents the update.

Capacitance is measured in farads, inductance in henries and resistor tolerance in percent. `isElectrolytic()` returns the polarity flag according to the simplified model used in this assignment.

## 3. Polymorphism and Operators

```cpp
Base *component = new Resistor(100, 5);
std::cout << *component;
std::cout << component->metric();
delete component;
```

Although the pointer has type `Base*`, virtual calls execute the methods of `Resistor`.

Type-specific methods are accessed through `dynamic_cast`:

```cpp
Base &object = collector[0];
if (auto *r = dynamic_cast<Resistor*>(&object)) {
    std::cout << r->tolerance();
}
```

An unsuccessful pointer cast returns `nullptr`.

The conversion operator returns `metric()`:

```cpp
Resistor r(100, 5);
double value = static_cast<double>(r); // 100
```

Equality compares impedance magnitudes rather than component types or individual fields:

```cpp
Resistor a(100, 5);
Resistor b(100, 10);
bool equal = a == b; // true
```

The comparison uses `abs(a.metric() - b.metric()) < 1e-6`.

## 4. Collector Class

The container stores pointers in its own dynamically allocated array:

```cpp
Base **data;
std::size_t size;
std::size_t capacity;
```

The initial capacity is 5. When the array is full, its capacity doubles. Reallocation copies pointers, not the objects themselves.

| Method | Description |
|---|---|
| `add(Base*)` | Adds a component and takes ownership |
| `remove(Base*)` | Deletes the specified component and shifts remaining pointers |
| `len() const` | Returns the number of components |
| `operator[]` | Returns a reference to a component; throws on invalid index |
| `sum_metrics() const` | Returns the sum of component metrics |
| `swap(Collector&)` | Exchanges storage, size and capacity |

The container maintains `0 <= size <= capacity`. Null pointers and duplicate pointer addresses are ignored. Each stored object must be owned by only one collector.

```cpp
Collector collector;
collector.add(new Resistor(100, 5));
collector.add(new Capacitor(0.0001, true));
collector.add(new Inductor(0.5, false));
```

The caller must pass dynamically allocated objects and retains ownership if insertion throws before the pointer is stored. Stack objects must not be passed to `add()`.

`sum_metrics()` adds individual impedance magnitudes; it does not calculate the equivalent impedance of an electrical circuit.

## 5. Copy and Move Semantics

### 5.1 Polymorphic Copying

Each derived class implements `clone()`. For example:

```cpp
std::unique_ptr<Base> clone() const override {
    return std::make_unique<Resistor>(*this);
}
```

The copy preserves the actual derived type and avoids object slicing.

### 5.2 Collector Ownership

`Collector` provides destruction, copy construction, move construction and a unified assignment operator:

```cpp
~Collector();
Collector(const Collector &other);
Collector(Collector &&other) noexcept;
Collector &operator=(Collector other);
```

The copy constructor allocates a separate array and clones every stored object. If cloning throws, previously created copies and the array are released.

The move constructor transfers the array pointer, size and capacity, then resets the source to an empty state.

Assignment uses copy-and-swap. The by-value parameter is constructed by copying or moving, depending on the argument. After swapping resources, its destructor releases the destination's previous contents.

The destructor deletes every stored component through its base pointer and then releases the pointer array with `delete[]`.

## 6. Input and Output

Input consists of whitespace-separated fields without class names or units.

| Class | Input | Example output |
|---|---|---|
| `Resistor` | `100 5` | `Resistor: R=100 tol=5%` |
| `Capacitor` | `0.0001 1` | `Capacitor: C=0.0001 F polar=1` |
| `Inductor` | `0.5 0` | `Inductor: L=0.5 H air_core=0` |

Boolean fields use `0` and `1`. The output is intended for display, not direct parsing by the input operator.

At 50 Hz, the example components have the following metrics:

```text
Resistor:   100 Ω
Capacitor:   31.8309886 Ω
Inductor:   157.0796327 Ω
Sum:        288.9106213 Ω
```

The demonstration program prints the components and their metrics, checks derived types, reads a resistor from standard input and demonstrates cloning, copying, moving and removal.

## 7. Time Complexity

Let `n` be the number of stored components and `m` the number of components previously owned by the destination of an assignment.

| Operation | Complexity |
|---|---|
| Default construction | `O(1)` |
| `add()` | `O(n)` |
| `remove()` | `O(n)` |
| `len()`, `operator[]` | `O(1)` |
| `sum_metrics()` | `O(n)` |
| Copy construction | `O(n)` |
| Copy assignment | `O(n + m)` |
| Move construction | `O(1)` |
| Move assignment | `O(m)` |
| Destruction | `O(n)` |

Insertion uses a linear duplicate-pointer check. Removal uses a linear search followed by shifting pointers. Storage requires `O(capacity)` space for the array, plus memory for the owned components.

## 8. Testing

The `Electronics` test suite contains 10 Google Test tests.

| Test | Description |
|---|---|
| `Metrics` | Checks impedance formulas for all three classes |
| `SpecificMethods` | Checks tolerance, polarity and air-core flags |
| `DynamicCast` | Checks successful and unsuccessful casts |
| `CollectorSum` | Checks collection size and metric sum |
| `StreamOutput` | Checks component names and output fields |
| `StreamInput` | Reads components from a string stream |
| `EqualityAndConversion` | Checks equality, epsilon and conversion to `double` |
| `BoundaryCases` | Checks invalid dimensions, zero resistance and empty storage |
| `Clone` | Checks independent polymorphic copying |
| `MemoryManagement` | Checks deletion through base pointers and collection removal |

Test result:

```text
[==========] 10 tests from 1 test suite ran.
[  PASSED  ] 10 tests.
```

## 9. Build Instructions

Requirements: a C++20 compiler supporting the configured GCC/Clang flags, CMake 4.1 or newer, and Google Test. CMake downloads Google Test through `FetchContent` if it is not installed.

Run the following commands from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build --target lab_04 lab_04_tests
```

Run the demonstration:

```bash
./build/lab_04/lab_04
```

Run the tests:

```bash
./build/lab_04/lab_04_tests
```

Alternatively, run the Lab 04 tests through CTest:

```bash
ctest --test-dir build -R '^Electronics\.' --output-on-failure
```

## 10. Sanitizers and Memory Leaks

The root CMake configuration uses `-Wall`, `-Wextra` and `-Wpedantic`. AddressSanitizer and UndefinedBehaviorSanitizer are enabled by default during compilation and linking:

```cmake
option(ENABLE_SANITIZERS "Enable sanitizers" ON)

if (ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif ()
```

The sanitizer-enabled test run completed without reported sanitizer errors.

LeakSanitizer was unavailable in the AppleClang runtime used for testing. A separate build without sanitizer instrumentation was therefore checked using the macOS `leaks` utility:

```bash
cmake -S . -B cmake-build-leaks -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=OFF
cmake --build cmake-build-leaks --target lab_04_tests
leaks --atExit -- ./cmake-build-leaks/lab_04/lab_04_tests
```

Result:

```text
[  PASSED  ] 10 tests.
Process 55976: 0 leaks for 0 total leaked bytes.
```

No leaks were reported in the executed test scenarios. The utility reported restricted access to memory contents, but completed its analysis. The build also produced one warning in the Google Test dependency concerning a character type conversion.
