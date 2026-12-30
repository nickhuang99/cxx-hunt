# Issue draft (candidate bug — HP 须复现后才提)

**Title**: C++: ftlc accepts a non-constant expression as the argument of `explicit(...)` (P0892R2)

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 neg_nonconst.cpp -o out`
**Standard**: ISO C++20 [dcl.spec.auto] / [dcl.fct.spec] — the operand of the explicit-specifier is a bool contextual-conversion constant expression; P0892R2 § wording: `explicit ( constant-expression )` requires a constant expression (cppreference `language/explicit.html`).
**Dedup**: GitHub search `repo:rysana-os/ftlc explicit specifier constant expression` → only #701 (unrelated FTM issue); `repo:rysana-os/ftlc explicit bool` → 47 hits checked (titles), none about a non-constant argument being accepted. Own issues #1211-#1263: none.

## neg_nonconst.cpp (minimum)
```cpp
int n = 0;
struct X { explicit(n) X(int) {} };
int main() { X x(1); (void)x; return 0; }
```
**Expected** (gcc 16.2.0): `error: the value of 'n' is not usable in a constant expression`
**Expected** (clang 23.1.7): `error: explicit specifier argument is not a constant expression`
**Got** (ftlc 0.5.5): compiles rc=0, runs rc=0 (accepts it silently).
