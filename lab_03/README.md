# Lab 03 — Interval Set

## Overview

This laboratory work is part of the **Object-Oriented Programming** course at the Moscow Aviation Institute (MAI), Department 806.

The objective is to implement a custom set container in **C++20**, using a dynamically allocated array, manual memory management, and operator overloading.

**Variant 10** requires implementing a set of intervals with automatic merging of overlapping or touching intervals.

The project demonstrates:

- Object-oriented programming principles
- Dynamic memory allocation and management
- The Rule of Five
- Copy and move semantics
- Operator overloading
- Sorted data storage
- Interval merging and normalization
- Set operations: union, intersection, and difference
- Unit testing with Google Test
- Memory safety checking with sanitizers

The implementation does not use STL containers or smart pointers.

---

## 1. Assignment

Implement two classes:

1. **`Interval`** — represents an interval with two endpoints.
2. **`IntervalSet`** — represents a collection of intervals stored in a dynamically allocated array.

The `IntervalSet` class must maintain the following invariants:

- Intervals are sorted by their left endpoints.
- Intervals do not overlap.
- Touching intervals are merged automatically.
- Each interval satisfies `left <= right`.
- The number of stored intervals never exceeds the allocated capacity.

For example, inserting:

```text
(1, 4)
(7, 10)
(3, 8)
```

produces:

```text
{ (1, 10) }
```

The interval `(3, 8)` overlaps both existing intervals, so all three are merged.

Similarly:

```text
(1, 5) + (5, 9) = (1, 9)
```

Touching intervals are treated as connected and merged.

**Note:** Parentheses are used for the textual representation of intervals. The implementation treats their endpoints as included.

---

## 2. Project Structure

```text
lab_03/
├── include/
│   ├── Interval.h
│   └── IntervalSet.h
├── src/
│   ├── Interval.cpp
│   └── IntervalSet.cpp
├── test/
│   └── IntervalSet_test.cpp
├── CMakeLists.txt
└── README.md
```

| File | Description |
|---|---|
| `include/Interval.h` | Declaration of the `Interval` class |
| `include/IntervalSet.h` | Declaration of the `IntervalSet` class |
| `src/Interval.cpp` | Implementation of interval operations |
| `src/IntervalSet.cpp` | Implementation of the interval set |
| `test/IntervalSet_test.cpp` | Unit tests using Google Test |
| `CMakeLists.txt` | Build configuration |
| `README.md` | Laboratory documentation |

---

## 3. Interval Class

The `Interval` class represents an interval:

```text
I = (left, right), where left <= right
```

It contains two private fields:

```cpp
double left;
double right;
```

### 3.1 Constructors

The class provides:

- A default constructor.
- A parameterized constructor accepting the left and right endpoints.

The parameterized constructor validates the interval boundaries.

If `left > right`, it throws `std::invalid_argument`.

This guarantees that every successfully constructed interval satisfies the required invariant.

### 3.2 Comparison Operators

The equality operator compares both endpoints:

```cpp
bool operator==(const Interval &other) const;
```

Two intervals are equal when:

```text
left1 == left2 && right1 == right2
```

The less-than operator uses lexicographical ordering:

```cpp
bool operator<(const Interval &other) const;
```

An interval is considered smaller when:

1. Its left endpoint is smaller.
2. Its left endpoint is equal, but its right endpoint is smaller.

Formally:

```text
I1 < I2 if:
    left1 < left2
    OR
    left1 == left2 && right1 < right2
```

This ordering supports sorted interval storage.

### 3.3 Accessors

The class provides access to interval boundaries through:

```cpp
double get_left() const;
double get_right() const;
```

These methods allow `IntervalSet` to inspect interval endpoints without directly accessing private fields.

### 3.4 Output Operator

The overloaded stream insertion operator allows an interval to be printed using:

```cpp
std::cout << interval;
```

Example output:

```text
(1, 5)
```

---

## 4. IntervalSet Class

The `IntervalSet` class manages a dynamically allocated array of `Interval` objects.

Its primary data members are:

```cpp
Interval *data_;
std::size_t size_;
std::size_t capacity_;
```

Where:

- `data_` points to the dynamically allocated array.
- `size_` stores the number of valid intervals.
- `capacity_` stores the number of intervals that can be stored without reallocating memory.

The container maintains:

```text
0 <= size_ <= capacity_
```

### 4.1 Storage Invariants

For any two consecutive intervals:

```text
I_i     = (l_i, r_i)
I_(i+1) = (l_(i+1), r_(i+1))
```

The following condition holds:

```text
r_i < l_(i+1)
```

This guarantees that stored intervals neither overlap nor touch.

Because the intervals are sorted, their order is deterministic.

For example:

```text
{ (1, 3), (6, 9), (12, 15) }
```

### 4.2 Dynamic Memory Allocation

The container allocates its storage using:

```cpp
new Interval[capacity]
```

and releases it using:

```cpp
delete[] data_;
```

Memory ownership belongs exclusively to the `IntervalSet` object.

The implementation uses a capacity growth strategy to avoid allocating a new array for every insertion.

When the array becomes full, its capacity is increased by doubling.

For example:

```text
Capacity: 4 → 8 → 16 → 32 → 64
```

This reduces the number of reallocations during repeated insertions.

---

## 5. Rule of Five

Because `IntervalSet` owns dynamically allocated memory, it implements the Rule of Five.

The five special member functions are:

1. Destructor
2. Copy constructor
3. Copy assignment operator
4. Move constructor
5. Move assignment operator

### 5.1 Destructor

The destructor releases the dynamically allocated array:

```cpp
~IntervalSet();
```

The array is deleted using `delete[]`.

This prevents memory leaks when an `IntervalSet` object is destroyed.

### 5.2 Copy Constructor

The copy constructor creates an independent copy of another set.

```cpp
IntervalSet(const IntervalSet &other);
```

It:

1. Allocates a new array.
2. Copies the stored intervals.
3. Preserves the logical contents of the original set.

The original and copied objects do not share dynamically allocated storage.

Example:

```cpp
IntervalSet a;
a.add(Interval(1, 5));

IntervalSet b(a);

b.add(Interval(10, 15));
```

Modifying `b` does not affect `a`.

### 5.3 Copy Assignment Operator

The copy assignment operator uses the **copy-and-swap idiom**.

```cpp
IntervalSet &operator=(const IntervalSet &other);
```

The algorithm:

1. Checks for self-assignment.
2. Creates a temporary copy of the source.
3. Swaps the internal resources with the temporary object.
4. Returns a reference to the current object.

When the temporary object is destroyed, it releases the previous resources.

This approach provides the strong exception guarantee for copying: if creating the temporary copy fails, the destination remains unchanged.

### 5.4 Move Constructor

The move constructor transfers ownership of the dynamically allocated array.

```cpp
IntervalSet(IntervalSet &&other) noexcept;
```

Instead of copying all intervals, the destination takes ownership of the source array.

The source object is reset to a valid empty state.

This operation has constant time complexity:

```text
O(1)
```

### 5.5 Move Assignment Operator

The move assignment operator:

```cpp
IntervalSet &operator=(IntervalSet &&other) noexcept;
```

performs the following operations:

1. Checks for self-move-assignment.
2. Releases the destination's existing array.
3. Transfers ownership of the source array.
4. Resets the source object.
5. Returns `*this`.

Move operations avoid unnecessary deep copying.

---

## 6. Adding Intervals

The `add()` method inserts an interval while preserving the container invariants.

```cpp
bool add(const Interval &interval);
```

The method returns:

- `true` if the set changes.
- `false` if the inserted interval is already completely covered by an existing interval.

### 6.1 Insertion Without Overlap

Suppose the set contains:

```text
{ (1, 3), (8, 10) }
```

Adding:

```text
(5, 6)
```

produces:

```text
{ (1, 3), (5, 6), (8, 10) }
```

The interval is inserted into its correct sorted position.

### 6.2 Merging Overlapping Intervals

Suppose the set contains:

```text
{ (1, 5), (8, 12) }
```

Adding:

```text
(4, 9)
```

produces:

```text
{ (1, 12) }
```

The new interval overlaps both existing intervals.

The merged boundaries are calculated as:

```text
new_left  = min(all overlapping left endpoints)
new_right = max(all overlapping right endpoints)
```

### 6.3 Merging Touching Intervals

Suppose the set contains:

```text
{ (1, 5), (10, 15) }
```

Adding:

```text
(5, 10)
```

produces:

```text
{ (1, 15) }
```

Because the intervals touch at their endpoints, they are merged.

### 6.4 Duplicate and Contained Intervals

Suppose the set contains:

```text
{ (1, 10) }
```

Adding:

```text
(3, 7)
```

does not change the set.

Therefore:

```cpp
set.add(Interval(3, 7));
```

returns `false`.

### 6.5 Complexity

The insertion algorithm may need to:

- Search for the correct position.
- Merge several intervals.
- Shift array elements.
- Reallocate storage if necessary.

The overall worst-case time complexity is:

```text
O(n)
```

where `n` is the number of stored intervals.

---

## 7. Removing Intervals

The `remove()` method removes the region represented by the specified interval according to the implementation's boundary convention.

```cpp
bool remove(const Interval &interval);
```

The method examines existing intervals and constructs the remaining portions.

### 7.1 Removing an Existing Interval

Initial set:

```text
{ (1, 5), (10, 15) }
```

Remove:

```text
(1, 5)
```

Result:

```text
{ (10, 15) }
```

### 7.2 Removing a Middle Section

Initial set:

```text
{ (1, 10) }
```

Remove:

```text
(4, 6)
```

Result:

```text
{ (1, 4), (6, 10) }
```

**Boundary convention:** This implementation retains the endpoints of the removed region when splitting an interval. It is therefore an approximation of geometric subtraction using closed intervals.

Mathematically, the exact difference is:

```text
[1, 10] \ [4, 6] = [1, 4) ∪ (6, 10]
```

Representing that exact result would require support for open and half-open intervals.

### 7.3 Complexity

The removal algorithm processes the stored intervals and builds the resulting set.

Its cost depends on the number of intervals and the insertions performed while constructing the result.

---

## 8. Membership Operations

The class provides two equivalent membership interfaces:

```cpp
bool contains(const Interval &interval) const;
bool operator()(const Interval &interval) const;
```

An interval is considered contained if it is completely covered by an existing interval.

For example:

```text
Set: { (1, 10) }
```

The following intervals are contained:

```text
(1, 10)
(3, 7)
(5, 5)
```

The following intervals are not contained:

```text
(0, 5)
(8, 12)
(15, 20)
```

Example:

```cpp
IntervalSet set;

set.add(Interval(1, 10));

bool a = set.contains(Interval(3, 7));
bool b = set(Interval(3, 7));
```

Both expressions return `true`.

---

## 9. Operator Overloading

The class overloads operators to provide a convenient interface for manipulating sets.

### 9.1 Addition Assignment

```cpp
IntervalSet &operator+=(const Interval &interval);
```

Example:

```cpp
IntervalSet set;

set += Interval(1, 5);
set += Interval(5, 10);
```

Result:

```text
{ (1, 10) }
```

The operator modifies the current object and returns `*this`.

### 9.2 Subtraction Assignment

```cpp
IntervalSet &operator-=(const Interval &interval);
```

Example:

```cpp
set -= Interval(4, 6);
```

The operator delegates to the interval removal logic.

### 9.3 Union Operator

```cpp
IntervalSet operator|(const IntervalSet &other) const;
```

The union contains all points covered by either set.

Example:

```text
A = { (1, 5), (10, 15) }
B = { (4, 12) }
```

Result:

```text
A | B = { (1, 15) }
```

The operation returns a new set without modifying either operand.

### 9.4 Intersection Operator

```cpp
IntervalSet operator&(const IntervalSet &other) const;
```

The intersection contains regions covered by both sets.

For two intervals:

```text
A = (a, b)
B = (c, d)
```

their intersection, when nonempty, is:

```text
A & B = (max(a, c), min(b, d))
```

Example:

```text
A = { (1, 8) }
B = { (5, 12) }
```

Result:

```text
A & B = { (5, 8) }
```

If the intervals do not overlap, their intersection is empty.

### 9.5 Difference Operator

```cpp
IntervalSet operator-(const IntervalSet &other) const;
```

The difference operator creates a new set by applying the implemented removal operation to the intervals of the right operand.

Example:

```text
A = { (1, 10) }
B = { (4, 6) }
```

Result:

```text
A - B = { (1, 4), (6, 10) }
```

The operation follows the same closed-endpoint approximation described in Section 7.

### 9.6 Equality Operators

```cpp
bool operator==(const IntervalSet &other) const;
bool operator!=(const IntervalSet &other) const;
```

Two sets are equal when they contain the same canonical intervals.

Example:

```text
A = { (1, 5), (10, 15) }
B = { (10, 15), (1, 5) }
```

After canonicalization, both sets have the same representation.

Therefore:

```text
A == B → true
A != B → false
```

### 9.7 Output Operator

```cpp
std::ostream &operator<<(std::ostream &os, const IntervalSet &set);
```

The operator prints intervals in sorted order.

Example:

```cpp
std::cout << set;
```

Output:

```text
{ (1, 5), (10, 15) }
```

---

## 10. Time Complexity

Let `n` denote the number of intervals in the set.

| Operation | Time Complexity |
|---|---|
| Default construction | `O(1)` |
| Destruction | `O(n)` |
| Copy construction | `O(n)` |
| Copy assignment | `O(n)` |
| Move construction | `O(1)` |
| Move assignment | `O(n)` worst case |
| `add()` | `O(n)` |
| `contains()` | `O(n)` |
| `operator()` | `O(n)` |
| Equality comparison | `O(n)` |
| Output | `O(n)` |

For operations involving two sets, complexity depends on the number of stored intervals and the number of insertions or removals required to construct the result.

The dynamic array requires:

```text
O(capacity)
```

storage.

---

## 11. Testing

Unit tests are implemented using **Google Test**.

The tests verify the behavior of the container, interval normalization, memory ownership, and overloaded operators.

### 11.1 Test Coverage

| Test | Description |
|---|---|
| `EmptySet` | Checks the initial empty state |
| `AddInterval` | Adds a new interval |
| `AddDuplicate` | Rejects an unchanged duplicate |
| `AddContainedInterval` | Rejects an interval already covered |
| `MergeOverlappingIntervals` | Merges overlapping intervals |
| `MergeTouchingIntervals` | Merges intervals sharing endpoints |
| `InsertInSortedOrder` | Preserves sorted storage |
| `RemoveExistingInterval` | Removes an existing interval |
| `RemoveMissingInterval` | Handles removal of a missing interval |
| `RemoveMiddleInterval` | Splits an interval according to the chosen convention |
| `ContainsAndCallOperator` | Checks both membership interfaces |
| `CopyConstructor` | Verifies independent copying |
| `CopyAssignment` | Verifies copy assignment |
| `MoveConstructor` | Verifies move construction |
| `MoveAssignment` | Verifies move assignment |
| `Union` | Tests set union |
| `Intersection` | Tests set intersection |
| `Difference` | Tests set difference |
| `Equality` | Tests equality comparisons |
| `OutputFormat` | Verifies stream output formatting |
| `StressTest` | Tests 1,000 insertions |

### 11.2 Test Results

The project was configured and built successfully using CMake.

All **23 registered tests** passed:

- 2 tests from previous laboratory works.
- 21 tests for Lab 03.

```text
100% tests passed, 0 tests failed out of 23

Total Test time (real) = 0.57 sec
```

The test run completed without reported sanitizer errors.

### 11.3 Stress Testing

The stress test performs 1,000 interval insertions.

It verifies that:

- The container handles repeated insertions.
- The number of stored intervals is correct.
- Duplicate insertions do not create additional elements.
- The container remains consistent after repeated operations.

---

## 12. Build Instructions

### 12.1 Requirements

- C++20-compatible compiler
- CMake 4.1 or compatible version
- Google Test
- macOS, Linux, or Windows with an appropriate toolchain

The root CMake configuration attempts to locate Google Test and downloads it through `FetchContent` if it is unavailable.

### 12.2 Configure the Project

From the repository root:

```bash
cmake -S . -B build
```

### 12.3 Build the Project

```bash
cmake --build build
```

To build only the Lab 03 test executable:

```bash
cmake --build build --target lab_03_tests
```

### 12.4 Run All Tests

```bash
ctest --test-dir build --output-on-failure
```

### 12.5 Run Lab 03 Tests

```bash
./build/lab_03/lab_03_tests
```

---

## 13. Sanitizers

The project uses compiler sanitizers to detect memory errors and undefined behavior.

### AddressSanitizer

AddressSanitizer can detect errors such as:

- Out-of-bounds memory access
- Use-after-free
- Double deletion
- Certain memory leaks, where leak detection is supported and enabled

### UndefinedBehaviorSanitizer

UndefinedBehaviorSanitizer detects various forms of undefined behavior, including:

- Signed integer overflow
- Invalid shifts
- Certain invalid pointer operations
- Other supported undefined operations

The root CMake configuration enables sanitizer instrumentation using:

```cmake
-fsanitize=address,undefined
```

Sanitizers should be enabled during both compilation and linking.

---

## 14. Code Formatting

The project uses `.clang-format` to maintain a consistent coding style.

To format all C++ source and header files in Lab 03, run the following command from the repository root:

```bash
find lab_03 -type f \( -name "*.cpp" -o -name "*.h" \) -exec clang-format -style=file -i {} +
```

The `-i` option modifies the files directly.

---

## 15. Implementation Notes

### Manual Memory Management

The implementation uses a raw dynamically allocated array instead of STL containers.

This makes memory ownership, allocation, copying, moving, and destruction explicit.

### Canonical Representation

Intervals are maintained in sorted order, and overlapping or touching intervals are merged.

This simplifies equality comparisons and helps prevent redundant storage.

### Copy and Move Semantics

Copy operations create independent objects, while move operations transfer ownership of allocated resources.

This demonstrates the difference between value semantics and resource ownership.

### Limitations

The implementation has several deliberate limitations:

1. It stores only closed intervals.
2. Exact geometric subtraction involving open endpoints cannot be represented.
3. Membership checking uses a linear search.
4. Insertion may require shifting array elements.
5. The implementation uses exact floating-point comparisons for interval endpoints.

These limitations are consistent with the educational scope and chosen representation.

---

## 16. Conclusion

This laboratory work demonstrates the implementation of a custom interval set using C++20 and manual dynamic memory management.

The completed implementation includes:

- A validated `Interval` class.
- A dynamically allocated `IntervalSet` container.
- Sorted interval storage.
- Automatic merging of overlapping and touching intervals.
- Deep copying and ownership transfer.
- The Rule of Five.
- Copy-and-swap assignment.
- Overloaded set operators.
- Google Test coverage.
- Sanitizer-enabled builds.

All 21 Lab 03 unit tests passed successfully.

The work provides practical experience with C++ object lifetime, dynamic memory ownership, operator overloading, and maintaining container invariants.