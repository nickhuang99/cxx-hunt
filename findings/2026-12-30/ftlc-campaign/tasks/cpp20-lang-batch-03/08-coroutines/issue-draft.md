# issue draft · std::terminate is usable without including <exception> (name lookup too lenient)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_missing_terminate.cpp`):
```cpp
#include <coroutine>
void g() { std::terminate(); }
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_missing_terminate.cpp -o /tmp/x; echo $?` → `0`.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++20 -O0)**:
- gcc: `error: 'terminate' is not a member of 'std'` (cc=1)
- clang: `error: no member named 'terminate' in namespace 'std'` (cc=1)

**Got (ftlc 0.5.5)**: compile rc=0, no diagnostic; binary runs rc=0.

**Standard / cppreference citation**:
- ISO C++20 [using.headers]/3: a translation unit shall include a header only outside of any declaration and before the first reference in that translation unit to any of the entities declared in that header.
- cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/program/terminate.html: std::terminate is declared in `<exception>`; `<coroutine>` does not declare it.

**ftlc source location hint**: name lookup for `std::` finds std library names regardless of which headers were included (no per-header visibility gating).

**Dedup search** (see dedup-search.txt): no duplicate found in repo:rysana-os/ftlc.
