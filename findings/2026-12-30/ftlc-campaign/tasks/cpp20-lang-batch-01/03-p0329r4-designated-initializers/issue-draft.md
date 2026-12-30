# issue draft · ftlc accepts designated initializers for a non-aggregate class (ill-formed per [dcl.init.aggr])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_designated_non_aggregate.cpp`):
```cpp
struct NA { private: int x; public: int y; };
int main() { NA n{ .y = 1 }; return n.y; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_designated_non_aggregate.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc cc=1 `error: designated initializers cannot be used with a non-aggregate type 'NA'`; clang cc=1 `error: initialization of non-aggregate type 'NA' with a designated initializer list`

**Got (ftlc 0.5.5)**: ftlc cc=0, program runs rc=1 (returns n.y=1; no diagnostic)

**Standard / cppreference citation**:
- ISO C++20 [dcl.init.aggr] — designated initializers may be used only with aggregate types; a class with a private non-static data member is not an aggregate (cppreference language/aggregate_initialization.html, "no private or protected direct non-static data members")

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- "designated initializer" total=5 (#315, #45, #201, #185, #256) — none about non-aggregate designated init
- "designated initializer non-aggregate" total=0
- "non-aggregate" total=4 (#1236, #1234, #384, #701) — unrelated
- "designated initializers non-aggregate" total=0
- "P0329R4" total=0

**Positive case**: the feature's normal use (case.cpp) compiles and runs identically on all three compilers — only this ill-formed edge is accepted.
