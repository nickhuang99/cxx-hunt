# issue draft · ftlc: structured binding declaration as an if-condition (P0963R3) is not supported — valid code rejected with "use of undeclared identifier"

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer** (`min_condition.cpp`):
```cpp
struct R { bool ok; operator bool() const { return ok; } };
int main() { R r{true}; if (auto [ok] = r) return ok ? 0 : 1; return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++26 -O0 min_condition.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**: cc=0, run rc=0 (the structured binding declaration is the condition; decision variable = the introduced e, contextually converted to bool — [stmt.pre]/4-6, [dcl.struct.bind]/4).

**Got (ftlc 0.5.5)**: cc=1 `error: use of undeclared identifier 'ok'` — the identifiers are not introduced for a structured-binding condition. The same message appears for the ill-formed `if (auto [ok, v] = std::pair(true,5))` (`neg_condition.cpp`), so ftlc never parses a condition structured binding at all: the C++17 init-statement form `if (auto [ok, v] = p; ok)` works (`case.cpp` line 8, ftlc would accept the first half), the bare condition fails.

**Standard / cppreference citation**:
- ISO C++26 [stmt.pre]/4: "If a structured-binding-declaration appears in a condition, the condition is a structured binding declaration ([dcl.pre])"; [dcl.struct.bind]/4: "the decision variable ... of the condition is e".
- cppreference `language/if.html` (condition / statement forms), `compiler_support/26.html` P0963R3 (gcc 15, clang 6 partial).

**Dedup search** (`dedup-search.txt`, 2026-12-30): "structured binding condition" total=0; "P0963" total=0. Not a duplicate.

**Positive case**: three-way `case.cpp` md5 abe83cfcaebcc877b7d13fb6bda0f1b8 (`init-stmt 5|cond 7|`) on gcc=clang; ftlc cc=1.
