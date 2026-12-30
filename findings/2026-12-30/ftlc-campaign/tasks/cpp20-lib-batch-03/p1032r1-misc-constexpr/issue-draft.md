# issue-draft · P1032R1 / C++23 leak — constexpr std::unique_ptr accepted under -std=c++20

**Title**: ftlc accepts constexpr std::unique_ptr under -std=c++20 (C++23 P2273R3 feature leaks into C++20)
**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Standard**: `-std=c++20 -O0`
**Severity**: accepts-ill-formed-in-this-std (feature leak across standard modes)

## Minimal repro
```cpp
#include <memory>
constexpr int f() { auto p = std::make_unique<int>(41); *p += 1; return *p; }
int main() { return f(); }
```
(full repro in `neg_constexpr_unique_ptr.cpp`; also `constexpr int f(){ std::unique_ptr<int> p; return p==nullptr; }`)

## Observed
| compiler | compile rc | run rc | note |
|---|---|---|---|
| gcc 16.2.0 | 1 | - | `variable 'p' of non-literal type 'std::unique_ptr<int, ...>' in 'constexpr' function only available with '-std=c++23'` |
| clang 23.1.7 | 1 | - | `variable of non-literal type '__detail::__unique_ptr_t<int>' cannot be defined in a constexpr function before C++23` |
| ftlc 0.5.5 | 0 | 0 | compiles, runs and prints `42` |

## Expected
constexpr `std::unique_ptr` (and its members) became usable in constant expressions only with
C++23 P2273R3 ([unique.ptr.single]); under `-std=c++20` a constexpr function with a
`std::unique_ptr` local is ill-formed in gcc/clang (diagnostic names P2273). The same for
`constexpr std::unique_ptr<int> p;` (non-literal class type).

## Note
This is the same shape as known #1233 (C++23 P2321R2 pair-from-tuple constructor leaks into
-std=c++17); P2273R3's constexpr unique_ptr is another C++23 library capability ftlc does not gate
off in C++20 mode.
