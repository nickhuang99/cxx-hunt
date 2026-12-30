# issue draft · ftlc accepts explicitly-defaulted copy assignment operator taking the class by value (ill-formed per [dcl.fct.def.default])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_defaulted_assign_by_value.cpp`):
```cpp
struct X { X& operator=(X) = default; };
int main() { X a, b; a = b; return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_defaulted_assign_by_value.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc cc=1 `error: defaulted declaration 'X& X::operator=(X)' does not match the expected signature`; clang cc=1 `error: the parameter for an explicitly-defaulted copy assignment operator must be an lvalue reference type`

**Got (ftlc 0.5.5)**: ftlc cc=0, program runs rc=0 (no diagnostic)

**Standard / cppreference citation**:
- ISO C++20 [dcl.fct.def.default]/2 — an explicitly-defaulted special member may differ from the implicitly-declared one only as listed (ref-qualifier for assignment, explicit object parameter, exception spec, const C& <-> C& parameter); a by-value parameter is not allowed (P0641R2 is the proposal that set these allowed differences: [dcl.fct.def.default] §2.4/2.5)

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- "defaulted copy assignment operator value" total=1 (#1185) — unrelated
- "explicitly defaulted operator= by value" total=1 (#1185) — unrelated
- "defaulted operator= by value" total=0
- "P0641R2" total=0
- "P0641" total=0
- "defaulted copy assignment operator parameter" total=3 (#1185, #193, #480) — none about by-value parameter

**Positive case**: the feature's normal use (case.cpp) compiles and runs identically on all three compilers — only this ill-formed edge is accepted.
