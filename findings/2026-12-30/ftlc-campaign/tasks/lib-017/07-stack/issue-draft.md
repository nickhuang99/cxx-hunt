# issue-draft — std::stack / std::queue: unconstrained constructor template accepts a foreign range

**status**: NEW candidate (HP must reproduce before filing); dedup-search.txt — no duplicate found.

**Title**: C++23: std::stack and std::queue accept a std::vector in a constructor (unconstrained `C2` template ctor)

**Version**: ftlc 0.5.5 (x64-linux); source snapshot HEAD 04df8fc49ed8
**Flags**: `-std=c++23 -O0` (see ../cmd.txt)

## Minimal repro
```cpp
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int> s(v);
  std::printf("%zu %d\n", s.size(), s.top()); return 0; }
```

## Observed
| compiler | cc | note |
|---|---|---|
| gcc 16.2.0 (`-std=c++23 -O0`) | 1 | `no matching function for call to 'std::stack<int>::stack(std::vector<int>&)'` |
| clang 23.1.7 (gcc16 libstdc++ headers) | 1 | `no matching constructor for initialization of 'std::stack<int>'` |
| ftlc 0.5.5 | **0** | runs and prints `2 2` |

Same for `std::queue<int> q(v)` (probe_queue.cpp) and `std::stack<int> s(std::move(v))` (probe_move.cpp).

## Why this is ill-formed
cppreference `container/stack/stack` (local mirror
`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/stack/stack.html`) lists the constructors:
`stack()`, `explicit stack(const Container&)`, `explicit stack(Container&&)`, copy/move,
`stack(InputIt, InputIt)` (since C++23), the allocator overloads, and
`stack(std::from_range_t, R&&)` (since C++23). There is **no** constructor that accepts an arbitrary
range object. With the default `Container = std::deque<int>`, a `std::vector<int>&` is not convertible
to `std::deque<int>` (different allocator/container type), so `std::stack<int> s(v)` has no viable
constructor — [container.adaptors] / LWG wording: the adaptor has only container/iterator-pair/from_range
constructors. Both gcc 16.2.0 and clang 23.1.7 reject it.

ftlc source: `src/rt/prelude/adaptors.hpp:26-27` (stack) and `:95-96` (queue):
```cpp
template <class C2> requires requires(const C2& x) { x.begin(); x.end(); }
explicit stack(const C2& x) : c(x.begin(), x.end()) {}
```
The requirement only checks that `C2` has begin/end — it does not require `C2` to be the container
type, nor does it restrict to `std::from_range`. So any range-like object (vector, list, …) is
accepted. `probe_valid.cpp` shows the legitimate forms (`std::stack<int, std::vector<int>>` with
Container const&/&& and the iterator range) work identically 3-way.

## Severity
accepts-ill-formed: ill-formed code compiles and runs in ftlc while gcc/clang reject. Related but
distinct issues: #648 (priority_queue default-constructible with deleted comparator), #1177 (vector
c(N, v, x) accepts non-allocator), #1093 (smart-pointer constraints).
