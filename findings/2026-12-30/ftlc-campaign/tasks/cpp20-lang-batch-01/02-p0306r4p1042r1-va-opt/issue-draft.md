# issue draft · ftlc accepts __VA_OPT__ nested inside its own replacement tokens (ill-formed per [cpp.replace])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_nested_va_opt.cpp`):
```cpp
#define A(...) __VA_OPT__(__VA_OPT__(1))
int main() { return A(1); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_nested_va_opt.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc cc=1 `error: '__VA_OPT__' may not appear in a '__VA_OPT__'`; clang cc=1 `error: __VA_OPT__ cannot be nested within its own replacement tokens`

**Got (ftlc 0.5.5)**: ftlc cc=0, macro expands and program runs rc=1 (no diagnostic)

**Standard / cppreference citation**:
- ISO C++20 [cpp.replace] — a __VA_OPT__ replacement list shall not contain another __VA_OPT__ (nested __VA_OPT__ is ill-formed)

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- "__VA_OPT__" total=0
- "nested VA_OPT" total=0
- "__VA_OPT__ nested" total=0
- "P0306R4" total=0

**Positive case**: the feature's normal use (case.cpp) compiles and runs identically on all three compilers — only this ill-formed edge is accepted.
