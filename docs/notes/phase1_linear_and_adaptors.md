# Module Note - phase1_linear_and_adaptors

## 1. Goal

- Implement STL-like subset of `vector`, `deque`, `stack`, and `queue`.
- Build reliable baseline containers for later heap/tree/hash modules.

## 2. API Surface

- `ds::vector<T>`: `push_back`, `emplace_back`, `insert`, `erase`, `reserve`, `resize`, `at`, iterators.
- `ds::deque<T>`: `push/pop front/back`, `emplace front/back`, `at`, index access.
- `ds::stack<T>` and `ds::queue<T>`: adaptor APIs based on `ds::deque<T>`.

## 3. Key Design Choices

- `vector`: contiguous storage + allocator-aware rule-of-five implementation.
- `deque`: ring-buffer storage with growth by reallocation.
- Adaptors: strict composition (`stack/queue -> deque`).

## 4. Testing

- Functional and boundary tests for `vector` / `deque`.
- Randomized cross-check:
  - `ds::vector` vs `std::vector`
  - `ds::deque` vs `std::deque`
- Behavior tests for `stack` (LIFO) and `queue` (FIFO).

## 5. Bugs & Fixes

- Fill this section after the first bugfix cycle and regression tests.

## 6. Reflection

- Practiced topics: RAII, allocator usage, copy/move semantics, exception boundaries.
