# ds_cpp_v1

C++20 data structure project for hands-on learning with TDD and STL-like APIs.

## Goals

- Build core data structures from scratch in namespace `ds::`.
- Use GoogleTest for unit tests and randomized cross-check tests.
- Keep APIs close to STL subset for smooth transfer to production C++.

## Modules (v1)

- Linear: `vector`, `deque`
- Adaptors: `stack`, `queue`, `priority_queue`
- Heap: binary heap algorithms
- Trees: `rb_tree`, `map`, `set`, `multimap`, `multiset`
- String: `trie` (a-z)
- Hash: chained `hash_table`, `unordered_map`, `unordered_set`

## Build (WSL / Linux recommended)

```bash
cmake -S . -B build -DDS_BUILD_TESTS=ON -DDS_BUILD_BENCH=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## One-Command Environment Setup (WSL Ubuntu 22.04)

Use the setup script to install dependencies and validate the toolchain/build:

```bash
bash scripts/setup_env.sh
```

Notes:

- The script uses `sudo` for `apt-get update/install`.
- Internet access is required (system packages + googletest download via CMake FetchContent).
- It runs configure, build, and tests automatically after installation.

Module test filtering example:

```bash
ctest --test-dir build -R vector
ctest --test-dir build -R rb_tree
```

## Learning Workflow per Module

1. Write or extend test cases first.
2. Implement minimal code to pass tests.
3. Add boundary and randomized cross-check tests.
4. Fill a note in `docs/notes/`.

Use template: `docs/notes/module_note_template.md`.
