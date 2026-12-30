# issue-draft — std::shift_left/shift_right: missing Cpp17MoveAssignable precondition and C++23 ranges::shift_left/right leak into C++20/17

**Repository**: rysana-os/ftlc
**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic, x86_64
**Flags**: `-std=c++20 -O0` (FTLC_NOCACHE=1)
**Related**: #1233 (C++23 feature leaks into C++17, same class of version-gate leak), #1097 (C++23 ranges algorithms omit constraints)

## 1. `std::ranges::shift_left` / `std::ranges::shift_right` accepted at `-std=c++20` (and `-std=c++17`)

`std::ranges::shift_left` / `shift_right` are C++23 (P2443R1 / cppreference `cpp/algorithm/ranges/shift`,
"since C++23", `__cpp_lib_shift` 202202L). ftlc exposes them at every standard (`-std=c++17/20/23` all cc=0);
libstdc++ 16.2 under gcc and clang rejects them at `-std=c++20` / `-std=c++17` with
`'shift_left' is not a member of 'std::ranges'`, and accepts only at `-std=c++23`.

```cpp
// repro_min.cpp
#include <algorithm>
#include <ranges>
#include <vector>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  auto r = std::ranges::shift_left(v, 2);
  return (int)(r.begin() - v.begin());
}
```

| compiler | -std=c++20 | -std=c++23 | note |
|---|---|---|---|
| gcc 16.2.0 | cc=1 | cc=0 | `'shift_left' is not a member of 'std::ranges'` |
| clang 23.1.7 (GCC16 headers) | cc=1 | cc=0 | same |
| **ftlc 0.5.5** | **cc=0, runs** | cc=0 | `ranges.hpp:5125-5128` has no std-version gate |

## 2. `std::shift_left` accepts a const element type (missing Cpp17MoveAssignable requirement)

ISO C++20 [alg.shift]/1: "For the overloads in namespace std, the type of `*first` meets the
Cpp17MoveAssignable requirements." A `const std::vector<int>::iterator` dereferences to `const int&`, not
move-assignable. gcc/clang reject with `assignment of read-only location '* __out'`; ftlc accepts (cc=0) and the
resulting binary writes through the const element (measured: `constas2` prints `233` after shifting a `const` view).

```cpp
// repro_min_const.cpp
#include <algorithm>
#include <vector>
int main() {
  const std::vector<int> v{1, 2, 3};
  auto e = std::shift_left(v.begin(), v.end(), 1);
  return (int)(e - v.begin());
}
```

ftlc `algorithm_more.hpp:900` `template <class It> It shift_left(It f, It l, long n)` has no constraint on `It`.

## Dedup
`dedup-search.txt`: GitHub search `repo:rysana-os/ftlc shift_left` → 0; local 1274-issue snapshot → 0 for
shift_left/shift_right/permutable/MoveAssignable. New issue candidate (HP to verify).
