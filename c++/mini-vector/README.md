 Mini Vector — C++ Project Brief

## Overview

Implement a simplified, reusable version of `std::vector` from scratch. Start with an integer-only dynamic array, then optionally generalise it using templates. The purpose is to understand memory ownership, contiguous storage, object lifetimes and performance, not to reproduce the entire standard library.

Estimated effort: 10–18 hours for the integer implementation, with additional time for the optional generic version. Use C++17 or later.

## Learning objectives

- Dynamic allocation and deallocation (`new[]` and `delete[]`).
- Constructors, destructors and RAII.
- Size versus capacity and contiguous memory.
- References, const correctness and operator overloading.
- Deep copying, move semantics and the Rule of Five.
- Bounds checking, exceptions and invariants.
- Amortised complexity, reallocation and reference invalidation.
- Separate compilation, CMake, automated tests and sanitizers.

## Project layout

```text
mini-vector/
├── include/
│   └── MiniVector.h
├── src/
│   ├── MiniVector.cpp
│   └── main.cpp
├── tests/
│   └── test_mini_vector.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

- `MiniVector.h`: class definition, private state and public API.
- `MiniVector.cpp`: implementations of the integer vector operations.
- `main.cpp`: small demonstration; no vector implementation logic.
- `test_mini_vector.cpp`: automated tests of the public API.
- `CMakeLists.txt`: library target, demo executable, test executable and CTest registration.
- `.gitignore`: build directories and generated binaries.

When converting to a template, definitions generally need to be visible at instantiation; consider a header-only implementation or an implementation header included by the public header.

## Constraints

- Do not use `std::vector` or another container as the underlying storage.
- You may use standard utilities such as `std::size_t`, `std::move`, `std::swap`, exceptions and algorithms when appropriate.
- Use `std::vector` in tests as a reference implementation if useful.
- Begin with integers. Do not attempt allocator support or full STL compatibility.
- Choose and document a geometric growth policy (doubling is a reasonable choice).
- No interactive CLI is required. Focus on the library.

## Core model and invariants

A vector has a storage pointer, a logical size and an allocated capacity. Decide the member names and types yourself.

```text
size = 3, capacity = 4
[10][20][30][  ]

After push_back(40):
size = 4, capacity = 4
[10][20][30][40]

After push_back(50), assuming doubling:
size = 5, capacity = 8
[10][20][30][40][50][  ][  ][  ]
```

The following must always hold:

- Size never exceeds capacity.
- Logical elements occupy indices 0 through size minus one in contiguous memory.
- Each allocated block has one owner and is released exactly once.
- An empty vector has size zero; it may retain allocated capacity.
- A moved-from vector remains valid, destructible and reusable. For this project, define it as empty with zero capacity.
- Unused slots are not accessible as logical elements.

## Required public behaviour

Choose your own exact signatures; the names below describe the contract, not an implementation.

| Operation | Required behaviour |
|---|---|
| Default constructor | Creates an empty vector |
| Destructor | Releases owned storage |
| `size()` | Returns number of logical elements |
| `capacity()` | Returns allocated element capacity |
| `empty()` | Reports whether size is zero |
| `push_back(value)` | Appends a value, growing storage if necessary |
| `pop_back()` | Removes last logical element; throws on empty for this project |
| `operator[]` | Provides unchecked indexed access, including const access |
| `at(index)` | Provides checked indexed access; throws `std::out_of_range` for invalid index |
| `reserve(n)` | Ensures capacity is at least n; does not change size or shrink storage |
| `clear()` | Removes all logical elements while retaining capacity |
| Copy constructor | Creates an independent copy |
| Copy assignment | Replaces contents with an independent copy; handles self-assignment |
| Move constructor | Transfers ownership without copying elements |
| Move assignment | Transfers ownership, releases old destination storage and handles self-move safely |

For simplicity, `pop_back()` need not return the removed value. Its checked empty behaviour is a deliberate project choice, not the C++17 `std::vector::pop_back()` contract.

## Implementation milestones

### Stage 1 — Basic storage and lifetime (1–2 hours)

Define the class, default constructor, destructor, size, capacity and empty operations. Think about the initial allocation policy and how the object behaves when no elements have been inserted.

### Stage 2 — Insertion and growth (2–4 hours)

Implement `push_back`, `reserve` and `pop_back`. Ensure that existing elements survive growth, and that allocation failure does not destroy the original contents. Decide how to grow from zero capacity and consider capacity arithmetic overflow.

### Stage 3 — Access and const correctness (1–2 hours)

Implement `operator[]`, `at` and `clear`. A non-const vector should permit modifying an element through indexed access; a const vector should not. Do not test invalid unchecked indexing by deliberately invoking undefined behaviour.

### Stage 4 — Copy semantics (2–3 hours)

Implement copy construction and copy assignment. Copies must own independent memory. Consider assignment into a non-empty destination, copying an empty vector and self-assignment. Preserve valid state if allocation fails.

### Stage 5 — Move semantics (1–3 hours)

Implement move construction and move assignment. Think about who owns the memory before and after a move, what happens to the destination's old allocation, and why the source must remain valid. Consider whether move operations can be marked `noexcept`.

### Stage 6 — Tests, build and cleanup (3–4 hours)

Create the CMake targets and tests. Enable compiler warnings, run the tests with sanitizers and document your design decisions. The estimates are approximate and include debugging.

## Example usage (illustrative, not implementation)

```cpp
MiniVector values;
values.push_back(10);
values.push_back(20);
values.push_back(30);
// size() == 3; capacity() >= 3
values[1] = 99;
// values.at(1) == 99
values.pop_back();
// size() == 2; remaining values: 10, 99
```

Copying should produce an independent object:

```cpp
MiniVector copy = values;
copy[0] = 100;
// values[0] is still 10
```

## Test plan

| Scenario | Expected result |
|---|---|
| Default construction | Empty, size zero |
| First insertion | Size one; inserted value accessible |
| Multiple growth events | All values preserved in order |
| Pop from non-empty vector | Size decreases; remaining values unchanged |
| Pop from empty vector | Documented exception |
| Reserve above current capacity | Capacity grows; size and values unchanged |
| Reserve below current capacity | No shrinking |
| Clear then reuse | Size zero after clear; later insertion works |
| Checked access at index equal to size | `std::out_of_range` |
| Const indexed access | Readable, not writable |
| Copy construction and assignment | Independent storage; correct contents |
| Copy empty vector | Valid empty result |
| Self-copy assignment | Contents preserved |
| Move construction and assignment | Contents transferred; source reusable |
| Self-move assignment | Valid state; no leaks or double frees |
| Destruction after copying/moving | No memory errors |
| Thousands of insertions | Correct size and values across reallocations |

For extra confidence, compare sequences of valid operations against `std::vector`. Test behaviour rather than requiring a particular capacity unless your own growth policy promises it.

## Complexity targets

| Operation | Target |
|---|---|
| size, capacity, empty, indexed access | O(1) |
| push_back without growth | O(1) |
| push_back with growth | O(n) |
| push_back over many insertions | Amortised O(1) |
| pop_back (integer version) | O(1) |
| reserve when reallocation is required | O(n) |
| Copy | O(n) element copying |
| Move construction | O(1) |

Consider why growing by one slot on every insertion is less efficient than geometric growth. Understand that a reallocation can invalidate pointers and references to elements.

## Build and verification

Suggested commands once you have written your CMake configuration:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

On Clang/GCC, enable `-Wall -Wextra -Wpedantic`. For a sanitizer build, use AddressSanitizer and UndefinedBehaviorSanitizer at compile and link time:

```bash
cmake -S . -B build-sanitize -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer -g" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
cmake --build build-sanitize
ctest --test-dir build-sanitize --output-on-failure
```

If using `assert`, ensure it is enabled for the test target. Sanitizers help find bugs but do not prove memory safety.

## Optional stretch goals

- Add `front()` and `back()` with documented empty behaviour.
- Add `begin()` and `end()` for range-based iteration.
- Benchmark geometric growth versus reserving capacity in advance.
- Convert to `MiniVector<T>` and test with `std::string`.

Important: a simple generic implementation using `new T[capacity]` constructs all capacity slots, requires suitable default construction and does not destroy individual elements on pop/clear. It is a useful learning exercise but not equivalent to `std::vector<T>`. A faithful generic implementation requires raw storage, explicit element construction/destruction and careful exception safety. Treat that as a separate advanced exercise, not a prerequisite for DSA.

## Questions to answer independently

1. Why are size and capacity separate?
2. What happens to a pointer into the vector after reallocation?
3. Why is a shallow copy dangerous for an owning pointer?
4. Why does the Rule of Five matter for this class?
5. How does moving differ from copying?
6. Why can a const reference avoid copying while introducing lifetime constraints?
7. Why is push_back amortised O(1) despite occasional O(n) reallocations?
8. What should happen if allocation fails during growth or copying?

## Definition of done

- All required integer-vector operations implemented and tested.
- Correct ownership through copying, moving and destruction.
- No sanitizer errors in the exercised test cases.
- Build reproducible with CMake and CTest.
- Able to explain the invariants, memory ownership and complexity without AI.
- README documents chosen growth policy and any limitations.

Use AI for syntax reminders, explanations and gentle debugging hints. Work out allocation, resizing and ownership logic independently. Do not let optional STL compatibility delay your next data structures project.
