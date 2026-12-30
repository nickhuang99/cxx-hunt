# issue draft · non-templated function with a trailing requires-clause accepted (should be ill-formed)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_nontemplate_requires.cpp`):
```cpp
// minimal repro: a requires-clause on a non-templated function is ill-formed
// ISO C++20 [dcl.decl]/5 "The optional requires-clause of an init-declarator or member-declarator
// shall not be present unless the declarator declares a templated function"
void bad(int) requires (sizeof(int) == 99) {}
int main() { return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_nontemplate_requires.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7)**: gcc: error: constraints on a non-templated function (cc=1); clang: error: non-templated function cannot have a requires clause (cc=1)

**Got (ftlc 0.5.5)**: ftlc 0.5.5: cc=0, no diagnostic, binary runs rc=0; note: for non-templated MEMBER functions ftlc DOES emit "constraints on a non-templated function" (probe_member_true.cpp cc=1, matching), so the gap is free (namespace-scope) functions only.

**Standard / cppreference citation**: ISO C++20 [dcl.decl]/5 "The optional requires-clause of an init-declarator or member-declarator shall not be present unless the declarator declares a templated function"; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constraints.html (requires-clause on non-template function is an error); ISO local /mnt/sda3/diabloforum/cxx-2026-12-02/dcl.decl.general.html ([Example 1] void f1(int a) requires true; // error: non-templated function)

**ftlc source location hint**: src/front/sema_classes.cpp:4263 "constraints on a non-templated function" is only reached in member_tail() (class-member path); free-function declarator path lacks the check.

**Dedup search** (see dedup-search.txt): GitHub search repo:rysana-os/ftlc (2026-12-30): `non-templated+requires` 0; `P1141` 0; `requires-clause` 9 hits (#1171 deleted member requires unsatisfied, #677 constrained variable template — all different); author:nickhuang99+requires 7 hits (none about non-template requires-clause). No duplicate found.
