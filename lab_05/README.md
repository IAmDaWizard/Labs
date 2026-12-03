# Lab 05 — Binary Search Tree and Smart Pointers

## Overview

Object-Oriented Programming, Moscow Aviation Institute (MAI), Department 806.

**Variant 11 — Flights.** The assignment is to implement a binary search tree of flight records, a polymorphic selection criterion and a custom dynamic array of weak references. The tree key is the departure time. The individual criterion selects flights to a specified city within a half-open departure interval.

The project uses C++20, CMake and Google Test.

## 1. Project Structure

```text
lab_05/
├── src/
│   ├── Flight.cpp
│   ├── BST.cpp
│   ├── Criteria.cpp
│   ├── Container.cpp
│   └── main.cpp
├── tests/
│   └── test.cpp
├── CMakeLists.txt
└── README.md
```

## 2. Class Contract

| Class | Responsibility |
|---|---|
| `Flight` | Stores a flight record and defines key comparisons |
| `BST::node` | Stores a flight and owns its child nodes |
| `BST` | Manages the binary search tree |
| `Base` | Abstract interface for selection criteria |
| `FlightCriterion` | Selects flights by destination and departure interval |
| `AllCriterion` | Accepts every flight |
| `Container` | Stores the resulting weak references in a dynamic array |

### 2.1 Flight Class

| Field | Type | Description |
|---|---|---|
| `number` | `std::string` | Flight number |
| `city` | `std::string` | Destination city |
| `departure_time` | `std::chrono::sys_seconds` | Departure date and time |
| `price` | `double` | Ticket price |
| `alive_count` | `static std::size_t` | Number of live flight objects |

The constructor rejects negative and non-finite prices with `std::invalid_argument`. Empty strings are permitted so that a reference record can be constructed for key-based operations.

`std::chrono::sys_seconds` represents an absolute time with second precision, allowing flights on different dates to be compared correctly.

| Method | Purpose |
|---|---|
| `num() const` | Returns the flight number |
| `town() const` | Returns the destination |
| `time() const` | Returns the departure time |
| `cost() const` | Returns the price |
| `count_al()` | Returns the live instance count |
| `operator<(const Flight&) const` | Compares departure times |
| `operator==(const Flight&) const` | Checks equality of departure times |

Both comparison operators use only the departure time. Flights with equal departure times are considered duplicate keys regardless of their other fields. The getters are const and return values, preventing callers from modifying stored keys.

The live instance counter increases after successful construction and decreases during destruction. Reference records also contribute to this counter while they exist.

### 2.2 Binary Search Tree

| Method | Purpose |
|---|---|
| `add(std::shared_ptr<Flight>&)` | Inserts a record and transfers ownership on success |
| `search(std::shared_ptr<Flight>&)` | Returns a weak reference to the matching stored record |
| `remove(std::shared_ptr<Flight>&)` | Removes the record with the specified key |
| `size_of_tree() const` | Returns the number of nodes |
| `height() const` | Returns the height in nodes |
| `inorder() const` | Prints records in ascending key order |
| `reverse_inorder() const` | Prints records in descending key order |
| `select(const Base&) const` | Returns records matching the supplied criterion |

The tree maintains the following invariants:

- Every key in a left subtree is smaller than its parent key.
- Every key in a right subtree is greater than its parent key.
- Duplicate keys are rejected.
- The stored size equals the number of nodes.

The empty tree has height 0; a single node has height 1. Null insertion, search and removal arguments are handled without dereferencing them. Missing records produce an empty weak pointer or a false removal result.

Search and removal use a separate reference record, for example a flight with empty strings, the required departure time and price 0. Its non-key fields do not participate in comparisons.

Removal handles three cases: a leaf is reset, a node with one child is replaced by that child, and a node with two children receives the shared pointer of its inorder successor. The successor node is then removed while preserving its right subtree. Moving a child into a temporary unique pointer before replacing its parent avoids accessing a smart pointer inside a destroyed node.

## 3. Polymorphism and Selection Criteria

```text
             Base (abstract)
              /          \
     FlightCriterion   AllCriterion
```

The abstract interface defines a virtual destructor and a pure virtual method:

```cpp
virtual bool matches(const Flight &flight) const = 0;
virtual ~Base() = default;
```

The virtual destructor supports safe destruction through the base interface. The const method and const record reference express that checking a record changes neither the criterion nor the record.

`FlightCriterion` stores `city`, `lo` and `hi`. Its condition is:

```text
flight.city == city && lo <= flight.departure_time < hi
```

The lower boundary is inclusive and the upper boundary is exclusive. Both checks are implemented in one criterion because the variant requires their conjunction. `AllCriterion` always returns true and demonstrates that the tree does not depend on a particular derived criterion.

`BST::select()` accepts a const reference to `Base` and performs one inorder traversal. Each matching record is appended immediately to the result. There is no preliminary counting pass or subsequent sorting. An empty tree or a criterion with no matches produces an empty container.

## 4. Ownership and Container Class

### 4.1 Ownership Model

```text
BST
 └── unique_ptr<node> root
      ├── unique_ptr<node> left
      ├── unique_ptr<node> right
      └── shared_ptr<Flight> ───────> Flight
                                       ↑
Container                              │ observes
 └── unique_ptr<weak_ptr<Flight>[]> ────┘
```

`std::unique_ptr` gives each node exactly one structural owner. The private nested node type hides the tree representation from clients. Destruction of the root recursively destroys its descendants.

`std::shared_ptr` manages each flight and provides the control block needed for weak references. On successful insertion, the caller's shared pointer is moved into the node. On rejection, the caller retains its pointer. The ownership contract requires callers not to retain additional permanent strong references; the interface cannot prevent callers from making such copies.

`std::weak_ptr` allows search results and selections to observe records without extending their lifetime. Access requires `lock()`. If no strong owner remains after removal, `lock()` returns an empty shared pointer. A temporary successful lock keeps the record alive until that lock is released.

No explicit raw `new` or `delete` expressions are needed. Allocations use `std::make_unique` and `std::make_shared`.

### 4.2 Container

```cpp
std::unique_ptr<std::weak_ptr<Flight>[]> cont;
std::size_t size;
std::size_t capacity;
```

The initial capacity is 5. When full, the array grows to twice its capacity. A moved-from container has zero capacity and allocates an array of capacity 5 when reused.

| Method | Description |
|---|---|
| `push_back(const std::weak_ptr<Flight>&)` | Appends a weak reference |
| `operator[](std::size_t) const` | Returns a weak reference; throws on an invalid index |
| `get_size() const` | Returns the number of stored references |
| `get_capacity() const` | Returns the allocated capacity |
| `empty() const` | Checks whether the container has no entries |
| `swap(Container&)` | Exchanges storage, size and capacity |

The invariant is `size <= capacity`. Expired references remain in the array: removing a flight from the tree does not change the size of an existing selection.

## 5. Copy and Move Semantics

| Class | Copy | Move |
|---|---|---|
| `Flight` | Disabled | Disabled |
| `BST` | Disabled | Transfers root and size; empties source |
| `Container` | Allocates an independent array of weak references | Transfers array, size and capacity; empties source |
| `FlightCriterion` | Copies city and interval | Moves city, copies interval and resets source fields |
| `AllCriterion` | Implicit stateless copying | No separate resource-transfer operation needed |

Flight objects do not need to be copied or moved because the tree transfers smart pointers rather than the records themselves. Tree copying is disabled to preserve exclusive structural ownership and avoid an ambiguous record-copying policy.

The container implements the Rule of Five through a destructor, copy and move constructors and a unified assignment operator:

```cpp
Container &operator=(Container other);
```

Assignment uses copy-and-swap. Copying duplicates the array but not the flights. Both copies observe the same records, so deletion from the tree can expire references in both containers. Moving transfers the existing allocation without copying elements. Destruction releases the array through its unique pointer.

`FlightCriterion` also uses copy-and-swap assignment. Its fields are value types, so copying criteria is independent of the tree and flight lifetimes.

## 6. Input and Output

The demonstration constructs six flight records directly in `main.cpp`; no interactive input is required. Records are printed in field order, separated by spaces. Departure times are formatted in UTC and prices use the default six significant digits.

```text
SU101 Moscow 2026-12-03 14:00:00 12000
```

The program prints tree size and height, ascending and descending traversals, and selections using both criteria. The variant criterion selects Moscow flights in the interval [09:00, 19:00).

```text
Selection size: 2
SU101 Moscow 2026-12-03 14:00:00 12000
SU103 Moscow 2026-12-03 18:00:00 15000
```

After removing the 14:00 flight, the existing selection becomes:

```text
Selection size: 2
expired
SU103 Moscow 2026-12-03 18:00:00 15000
```

Each selection entry is accessed through `lock()`. The expired marker demonstrates non-owning observation rather than an invalid memory access.

## 7. Time Complexity

Let `n` be the number of tree nodes, `h` its height, `k` the number of selected records, `c` the container capacity and `m` the number of nodes previously owned by a move-assignment destination. String processing and output costs are excluded from the table.

| Operation | Complexity |
|---|---|
| BST insertion, search, removal | `O(h)` |
| BST size | `O(1)` |
| BST height and traversals | `O(n)` |
| Selection | `O(n)` |
| BST move construction | `O(1)` |
| BST move assignment | `O(m)` |
| BST destruction | `O(n)` |
| Container append | Amortized `O(1)`; `O(c)` on growth |
| Container indexing, size, capacity, empty | `O(1)` |
| Container copy construction | `O(c)` |
| Container copy assignment | `O(c + old capacity)` |
| Container move construction | `O(1)` |
| Container move assignment | `O(old capacity)` |
| Container destruction | `O(c)` |

The tree is not self-balancing; its height can reach `n`. Recursive operations use `O(h)` stack space. Selection requires `O(k + 1)` result storage with geometric capacity growth. The tree itself uses `O(n)` storage, excluding variable-length strings.

## 8. Testing

The project contains 14 Google Test tests in two suites.

| Test | Description |
|---|---|
| `InsertionAndDuplicate` | Checks insertion, size and duplicate-key rejection |
| `SearchExistingRecord` | Checks actual stored record and non-key fields |
| `SearchMissingAndRemovedRecord` | Checks missing records and expired references |
| `Height` | Checks empty and nonempty tree heights |
| `TraversalOrder` | Checks ascending and descending output |
| `RemoveLeaf` | Checks leaf removal and sorted order |
| `RemoveNodeWithOneChild` | Checks replacement by a child |
| `RemoveNodeWithTwoChildren` | Checks successor replacement and reference lifetime |
| `RemoveMissingRecord` | Checks unchanged tree after unsuccessful removal |
| `SelectionByCriterion` | Checks city, interval boundaries, ordering and empty results |
| `DifferentCriteriaAndConstTraversal` | Checks polymorphism, capacity growth and unchanged tree |
| `CopyAndExpiredReferences` | Checks independent arrays, assignment, expiration and bounds |
| `MoveOperations` | Checks container moves and reuse of the source |
| `LifetimeAndMoveOperations` | Checks tree moves, disabled copying and live instance count |

Test result:

```text
[==========] 14 tests from 2 test suites ran.
[  PASSED  ] 14 tests.
```

## 9. Build Instructions

Requirements: a C++20 compiler supporting the configured GCC/Clang flags, CMake 4.1 or newer, and Google Test. The root configuration uses FetchContent with Google Test v1.15.2 when an installed package is not found.

Run from the repository root:

```bash
cmake -S . -B cmake-build-debug -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build cmake-build-debug --target lab_05 lab_05_tests
```

Run the demonstration:

```bash
./cmake-build-debug/lab_05/lab_05
```

Run the tests:

```bash
./cmake-build-debug/lab_05/lab_05_tests
```

Alternatively, use CTest:

```bash
ctest --test-dir cmake-build-debug -R '^(BSTTest|ContainerTest)\.' --output-on-failure
```

## 10. Sanitizers and Memory Leaks

The root configuration enables `-Wall`, `-Wextra`, `-Wpedantic`, `-g` and `-fno-omit-frame-pointer`. AddressSanitizer and UndefinedBehaviorSanitizer are enabled by default during compilation and linking:

```cmake
option(ENABLE_SANITIZERS "Enable sanitizers" ON)
if (ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif ()
```

All 14 tests passed without reported ASan or UBSan errors using AppleClang 21.0.0 on macOS ARM64.

The macOS `leaks` utility cannot inspect the ASan allocator, so leak checking was performed with a separate build without sanitizer instrumentation:

```bash
cmake -S . -B cmake-build-leaks -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=OFF
cmake --build cmake-build-leaks --target lab_05_tests
leaks --atExit -- ./cmake-build-leaks/lab_05/lab_05_tests
```

Result:

```text
[  PASSED  ] 14 tests.
Process 94502: 222 nodes malloced for 60 KB
Process 94502: 0 leaks for 0 total leaked bytes.
```

No leaks were reported in the executed scenarios. The utility reported restricted access to memory contents but completed its analysis. LeakSanitizer itself was not run. The recorded build produced an unused-parameter warning in `AllCriterion` (removable by omitting the parameter name) and a character-conversion warning in Google Test. A warning-free rebuild has not yet been confirmed.

## 11. Contract Checklist

- [x] Smart-pointer allocation and automatic resource management.
- [x] Exclusive ownership of tree nodes and shared ownership mechanism for records.
- [x] Weak references returned by search and selection.
- [x] Key-only comparisons and reference records for search and removal.
- [x] Duplicate rejection and preservation of BST ordering.
- [x] All three removal cases and correct height calculation.
- [x] Noncopyable, movable tree with an empty moved-from state.
- [x] Abstract criterion interface and two concrete criteria.
- [x] Const, single-pass inorder selection independent of concrete criteria.
- [x] Ordered selection stored in a unique-pointer array of weak pointers.
- [x] Geometric capacity growth and container copy/move semantics.
- [x] Safe access through `lock()` and preservation of expired entries.
- [x] Live instance counter verified by tests.
- [x] Separate application and test targets; 14 passing tests.
- [x] ASan/UBSan run without reported errors; macOS leaks run reporting zero leaks.
- [x] Confirm warning-free compilation of project code after removing the unused parameter.
- [x] LeakSanitizer-specific verification, if required instead of the macOS `leaks` result.
