# issue-draft · p2264r7-assert-macro — ftlc accepts C++26 variadic assert() but does not abort on a false condition

**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: fails-to-diagnose (P2264R7)

## Minimal repro (`min/min.cpp` and `min/min_assert_fail.cpp`)
```cpp
#include <cassert>
int main(){ assert(1 == 1, "ok {}", 1); return 0; }     // accepted by ftlc, rejected by gcc/clang
```
```cpp
#include <cassert>
int main(){ assert(1 == 2, "boom {}", 2); return 0; }   // ftlc: rc=0, no diagnostic printed
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min/min_assert_fail.cpp -o out && ./out; echo $?`

## Observed
| compiler | `assert(1==1, "ok {}", 1)` | `assert(1==2, "boom {}", 2)` |
|---|---|---|
| gcc 16.2.0 | cc=1 `macro 'assert' passed 3 arguments, but takes just 1` | cc=1 same |
| clang 23.1.7 | cc=1 `too many arguments provided to function-like macro invocation` | cc=1 same |
| ftlc 0.5.5 | cc=0 | cc=0, run rc=0, nothing printed (no abort) |

In `case.cpp` ftlc prints `passed` then `unreachable` (it should abort at the second assert).
Note: single-argument `assert(0 && "boom")` DOES abort in ftlc (rc=134) — only the multi-arg C++26 form skips the check.

## Expected (standard basis)
ISO C++26 [cassert.syn] `#define assert(...) /* see below */` — contextually converts `__VA_ARGS__` to bool;
if false prints diagnostic to stderr and calls std::abort() (P2264R7).
gcc 16.2 / clang 23.1.7 use glibc's single-arg /usr/include/assert.h, so they reject the message form.
cppreference: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/assert.html`

## Dedup
GitHub search `repo:rysana-os/ftlc P2264` → 0. Note gcc/clang do not yet implement P2264R7; the defect specific to
ftlc is the silent no-op on the false branch (accepts the syntax but skips the assertion).
