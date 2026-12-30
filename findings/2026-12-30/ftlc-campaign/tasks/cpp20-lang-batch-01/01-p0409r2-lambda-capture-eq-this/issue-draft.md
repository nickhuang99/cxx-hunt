# issue draft · ftlc accepts [=, this] lambda capture in a non-member function (ill-formed per [expr.prim.lambda.capture])

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_this_outside_member.cpp`):
```cpp
int main() { auto l = [=, this] { return 1; }; return l(); }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_this_outside_member.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc cc=1 `error: invalid use of 'this' in non-member function`; clang cc=1 `error: 'this' cannot be captured in this context`

**Got (ftlc 0.5.5)**: ftlc cc=0, binary runs rc=1 (no diagnostic; -Wall same)

**Standard / cppreference citation**:
- ISO C++20 [expr.prim.lambda.capture] — `this` may appear in a lambda capture-list only when the lambda is in a non-static member function (cppreference language/lambda.html, capture list: "this may only be captured ... in a non-static member function")

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; see dedup-search.txt):
- "lambda this outside member function" total=2 (#464, #341) — unrelated
- "this capture non-member" total=2 (#691 closed, #701 open) — unrelated
- "this in non-member lambda capture list" total=1 (#701) — unrelated
- "P0409R2" total=0

**Positive case**: the feature's normal use (case.cpp) compiles and runs identically on all three compilers — only this ill-formed edge is accepted.
