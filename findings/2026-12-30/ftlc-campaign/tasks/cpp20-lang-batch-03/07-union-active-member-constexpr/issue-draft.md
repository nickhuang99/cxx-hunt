# issue draft · reading an inactive union member in a constant expression accepted (should be ill-formed)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_union_inactive_constexpr.cpp`):
```cpp
// minimal repro: reading an inactive union member inside a constant expression is not a
// constant expression; C++20 [expr.const]/5.8 (lvalue-to-rvalue conversion applies to an object
// outside its lifetime -> not a constant expression)
union U { int i; unsigned char c; constexpr U() : i(1) {} constexpr ~U() {} };
constexpr int f() { U u; u.c = 65; return u.i; }
int main() { constexpr int x = f(); return x; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_union_inactive_constexpr.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7)**: gcc 16.2.0: error: accessing 'U::i' member instead of active 'U::c' member in constant expression (cc=1); clang 23.1.7: error: constexpr variable 'x' must be initialized by a constant expression (cc=1)

**Got (ftlc 0.5.5)**: ftlc 0.5.5: cc=0, binary runs and returns 65 (the stale int value read)

**Standard / cppreference citation**: ISO C++20 [expr.const]/5.8 (lvalue-to-rvalue conversion applied to a glvalue that refers to an object outside its lifetime / a non-active union member) + [class.union] note; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constant_expression.html (constant expression rules) + union.html

**ftlc source location hint**: const evaluator: union member active-tracking / read of inactive member not diagnosed in const_eval.

**Dedup search** (see dedup-search.txt): GitHub search repo:rysana-os/ftlc (2026-12-30): `inactive+union` 0; `union+constexpr` 1 (#701 FTM, unrelated); `accessing+inactive` 0; `constant+expression+union` 2 (#541 Apple silicon, #701); `P1330` 0; author:nickhuang99+union 1 (#1249 defaulted dtor union, unrelated). No duplicate found.
