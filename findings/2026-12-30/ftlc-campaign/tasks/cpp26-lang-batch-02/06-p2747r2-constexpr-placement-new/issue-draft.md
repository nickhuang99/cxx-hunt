# issue draft · ftlc: constexpr placement-new missing the [expr.const] 2.20.2 transparent-replaceability checks (two ill-formed constant expressions accepted)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++26 -O0`

**Minimal reproducer A** (`min_arena_buffer.cpp`):
```cpp
#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { alignas(S) unsigned char buf[sizeof(S)] = {}; S* p = new (buf) S(7); return p->x; }
static_assert(f() == 7);
int main() { return 0; }
```
**Minimal reproducer B** (`min_double_destroy.cpp`):
```cpp
#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { S s(1); S* p = new (&s) S(7); p->~S(); return 1; }
static_assert(f() == 1);
int main() { return 0; }
```

**Expected (gcc 16.2.0 / clang 23.1.7, -std=c++26 -O0)**:
- A: gcc cc=1 `cast from 'void*' is not allowed in a constant expression because pointed-to type 'unsigned char [4]' is not similar to 'S'`; clang cc=1 `placement new would change type of storage from 'unsigned char' to 'S'`.
- B: gcc cc=1 `destroying 's' outside its lifetime`; clang cc=1 `destroying object 's' whose lifetime has already ended`.
- (the valid P2747R2 form `S s(1); S* p = new (&s) S(7); return p->x;` IS accepted by all three — case.cpp.)

**Got (ftlc 0.5.5)**: both A and B cc=0, static_assert passes, runs 0.

**Standard / cppreference citation**:
- ISO C++26 [expr.const]/6.20: a new-expression is not allowed in a constant expression unless ... (2.20.2) the selected allocation function is a non-allocating form with allocated type T where (2.20.2.1) the placement argument points to an object that is transparently replaceable ([basic.life]) by the object created by the new-expression ... and (2.20.2.2) the placement argument points to storage whose duration began within the evaluation of E. `unsigned char buf[]` is not similar to S (fails 2.20.2.1); `s` after `S* p = new(&s) S(7)` already ended the lifetime of the original `s` (so the second destroy is outside lifetime).
- Local draft: `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.const.html` §(2.20.2).

**Dedup search** (`dedup-search.txt`, 2026-12-30): "constexpr placement new" total=0; "placement new constexpr" total=1 (#569 per-iteration placement-new codegen — unrelated). Not a duplicate.

**Note**: P2747R2's own FTM `__cpp_constexpr_placement_new` is absent in gcc/clang/ftlc (no macro defined anywhere; `__cpp_constexpr` gcc/clang 202406L vs ftlc 201304L = known #701).
