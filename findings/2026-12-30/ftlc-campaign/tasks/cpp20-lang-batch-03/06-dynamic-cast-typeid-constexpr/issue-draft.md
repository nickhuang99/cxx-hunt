# issue draft · typeid of a polymorphic null pointer glvalue accepted in a constant expression (should be ill-formed; runtime aborts)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`probe_typeid.cpp`):
```cpp
#include <typeinfo>
struct A { virtual ~A() {} };
constexpr int f() { A* p = nullptr; return typeid(*p) == typeid(A) ? 1 : 0; }
int main() { constexpr int x = f(); return x; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 probe_typeid.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7)**: gcc 16.2.0: error: 'constexpr int f()' called in a constant expression (cc=1); clang 23.1.7: error: constexpr function never produces a constant expression (cc=1)

**Got (ftlc 0.5.5)**: ftlc 0.5.5: cc=0, and the built binary aborts at run (rc=-6 SIGABRT) when evaluating the constexpr

**Standard / cppreference citation**: ISO C++20 [expr.const]/5 (constant expression cannot evaluate typeid on a polymorphic glvalue whose value is null / [expr.const] "an lvalue-to-rvalue conversion ...", and typeid of a polymorphic type in a constant expression requires the class to be have a reachable definition and the expression must be a constant expression); cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constant_expression.html + typeid.html

**ftlc source location hint**: src/front/sema_exprs.cpp / const evaluator: typeid on polymorphic lvalue is not rejected during constexpr evaluation.

**Dedup search** (see dedup-search.txt): GitHub search repo:rysana-os/ftlc (2026-12-30): `P1327` 0; `typeid` 4 hits (#239 closed typeid of polymorphic ref member, #1175 s.*p pointer-to-member, #91 library namespace, #284 abi demangle) — none about constexpr typeid; `bad_typeid` 0. author:nickhuang99 none about typeid. No duplicate found.
