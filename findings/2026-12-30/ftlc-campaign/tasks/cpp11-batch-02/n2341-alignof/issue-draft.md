# issue draft · alignof on void / incomplete type accepted without a diagnostic

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++11 -O0`

**Summary**: `alignof` applied to `void` or to an incomplete class type is ill-formed (`[expr.alignof]`: the operand shall be a type-id representing a complete object type other than a function type). GCC 16.2 and Clang 23.1.7 both diagnose; ftlc accepts both (cc=0) and evaluates them to 1.

```cpp
// repro_alignof_void.cpp
#include <cstdio>
int main(){ printf("%d\n", (int)alignof(void)); return 0; }   // gcc/clang: error; ftlc: cc=0, prints 1

// repro_alignof_incomplete.cpp
struct S;
int main(){ return (int)alignof(S); }                          // gcc/clang: error; ftlc: cc=0
```

**Expected** (gcc 16.2.0 / clang 23.1.7):
- gcc: `error: invalid application of '__alignof__' to incomplete type 'S'` / `invalid application of 'alignof' to a void type`
- clang: `error: invalid application of 'alignof' to an incomplete type 'void'` / `... to an incomplete type 'S'`

**Got** (ftlc 0.5.5): both compile rc=0; `alignof(void)` prints `1`; `alignof(S)` returns 1.

**Repro files**: `repro_alignof_void.cpp`, `repro_alignof_incomplete.cpp` (this dir), probes `ext_alignof_void.cpp`, `ext_alignof_incomplete.cpp`.

**Dedup**: see dedup-search.txt — no duplicate found.
