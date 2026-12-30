# issue draft · C++11: aggregate initialization of a class carrying an NSDMI accepted without error

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Minimal reproducer** (`min_aggregate_nsdmi_cpp11.cpp`):
```cpp
struct A { int x = 1; int y; };
int main() { A a = {1, 2}; return a.x + a.y; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++11 -O0 min_aggregate_nsdmi_cpp11.cpp -o /tmp/x` → rc=0, no diagnostic; `/tmp/x` exits 3.

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++11 -O0)**:
- gcc: `error: could not convert '{1, 2}' from '<brace-enclosed initializer list>' to 'A'` (cc=1)
- clang: `error: no matching constructor for initialization of 'A'` (cc=1)
Both accept the same code under `-std=c++14/17/20` (N3653 lifted the restriction in C++14); under `-std=c++11` an aggregate must have no brace-or-equal-initializers for non-static data members, so braced aggregate initialization is ill-formed.

**Got (ftlc 0.5.5)**: compile rc=0 in `-std=c++11`; also rc=0 in c++14/17/20 (correct there). So ftlc never enforces the C++11 rule.

**Standard / cppreference citation**:
- ISO C++11 [dcl.init.aggr]/1: "An aggregate is an array or a class with no user-provided constructors, no brace-or-equal-initializers for non-static data members, no private or protected non-static data members, no base classes, and no virtual functions."
- C++14 N3653 ("Member initializers and aggregates") removed the brace-or-equal-initializers clause.
- cppreference local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/aggregate_initialization.html` (list of disqualified items includes "no brace-or-equal-initializers for non-static data members (until C++14)").

**Observation (not part of the bug report)**: ftlc defines `__cpp_aggregate_nsdmi 201304L` in `-std=c++11` mode (gcc/clang do not) — the C++14 macro test, #701-class FTM discrepancy, not re-filed.

**Dedup search** (GitHub API repo:rysana-os/ftlc, 2026-12-30; raw queries in dedup-search.txt):
- `aggregate nsdmi` → 0 hits; `aggregate initializer` → 11 hits (#567, #344, #1120, #365, #185, #107, #201, #332, #9, #169 — aggregate-initialization semantics, none about NSDMI in C++11); two further queries returned rate-limit responses (recorded honestly).
- Closest open issue: #344 — different construct, not a duplicate.
