# issue draft · C++17: removed dynamic exception specification `throw(type-id-list)` accepted without error

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++17 -O0`

**Minimal reproducer** (`min_dynamic_spec.cpp`):
```cpp
void f() throw(int);
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++17 -O0 min_dynamic_spec.cpp -o /tmp/x` → rc=0, no diagnostic; `/tmp/x` exits 0. (A definition `void f() throw(int) {}` is also accepted.)

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++17 -O0)**:
- gcc: `error: ISO C++17 does not allow dynamic exception specifications` (cc=1)
- clang: `error: ISO C++17 does not allow dynamic exception specifications [-Wdynamic-exception-spec]` (cc=1)
Under `-std=c++11/14` both only warn (deprecated), so this is a C++17 removal.

**Got (ftlc 0.5.5)**: compile rc=0 in `-std=c++11`, `c++14`, `c++17`, `c++20`, `c++23` — never diagnosed. Note ftlc also reports `__cplusplus 202302L` for every `-std=` value, so the diagnostics cannot be keyed on the std macro today (separate observation).

**Standard / cppreference citation**:
- P0003R5 (Removing dynamic exception specifications), adopted for C++17; ISO C++17 [except.spec]/1 lists only noexcept-specification; [except.spec] note: dynamic exception specifications were removed.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/except_spec.html` heading "Dynamic exception specification (until C++17)", syntax block marked "(deprecated in C++11) (removed in C++17)".

**Note**: positive C++17 behavior (`noexcept` part of the function type, function-pointer conversion, `noexcept(expr)`, `throw()` == `noexcept(true)`, catch/throw) matches gcc/clang byte-for-byte (md5 8110f864e9a61bef69103de6090e7b03, 06e59e045b22a19d50cd80146afaa060).

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; raw queries in dedup-search.txt):
- `dynamic exception specification` → 0 hits; `dynamic exception specification removed` → 0 hits; `exception specification` → 0 hits.
- `dynamic exception` → 3 hits (#411 OpenMP, #384 native object files, #541 Apple silicon) — unrelated.
- `throw(int)` → 37 hits, all exception *handling* issues (#465 catch handlers, #860 variant::swap, #831 coroutine, …) — none about dynamic exception specifications.
- Closest open issue: **#421 "Lazy parsing of templates inherently accepts invalid code"** (base language accepts ill-formed code) — different construct, not a duplicate.
