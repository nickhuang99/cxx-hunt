# issue-draft — std::set::emplace does not constrain the argument; const char* accepted for set<int> and inserts garbage

## status
NEW candidate. Dedup (dedup-search.txt): no duplicate.

## Version
ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; flags `-std=c++11 -O0`

## Minimal repro (13-set-emplace/min_repro.cpp)
```cpp
#include <set>
#include <cstdio>
int main() { std::set<int> s; s.emplace("text"); std::printf("size=%zu\n", s.size()); return 0; }
```
| compiler | -std=c++11 cc | run |
|---|---|---|
| gcc 16.2.0 | 1 (`invalid conversion from 'const char*' to 'int'`) | n/a |
| clang 23.1.7 (gcc16 headers) | 1 (`cannot initialize a new value of type 'int' with an lvalue of type 'const char *'`) | n/a |
| **ftlc 0.5.5** | **0** | rc=0, prints `size=1` (a bogus int — observed value e.g. 4213360 — is inserted) |

## Standard basis
- ISO C++11 [associative.reqmts] / [container.requirements] `emplace(Args&&...)` requires `pair<iterator,bool>` and constructs a `value_type` from the forwarded arguments; `const char*` is not convertible to `int`, so `set<int>::emplace("text")` must be ill-formed (cppreference container/set/emplace).
- Consequence is not only a missing diagnostic: ftlc actually stores an indeterminate/garbage integer, so any program running under ftlc sees wrong data rather than a compile error.
