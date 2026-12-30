# issue draft · ftlc accepts redeclaration of the range-for init-statement variable (ill-formed per [stmt.ranged])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_redeclaration.cpp`):
```cpp
#include <vector>
int main() { std::vector<int> v{1}; for (int x = 0; int x : v) {} return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_redeclaration.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc cc=1 `error: redeclaration of 'int x'`; clang cc=1 `error: redefinition of 'x'`

**Got (ftlc 0.5.5)**: ftlc cc=0, program runs rc=0 (no diagnostic)

**Standard / cppreference citation**:
- ISO C++20 [stmt.ranged]/1 — the range-based for `for (init-statement opt for-range-declaration : range)` is equivalent to `{ init-statement opt auto&& range = ...; ... for-range-declaration = *begin; ... }`, so the range-declaration is in the same block scope as the init-statement and redeclaring the same name is ill-formed

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- "range-for init-statement redeclaration" total=0
- "redeclaration range-for" total=0
- "P0614R1" total=0
- "redeclaration" total=3 (#1036, #72, #444) — unrelated

**Positive case**: the feature's normal use (case.cpp) compiles and runs identically on all three compilers — only this ill-formed edge is accepted.
