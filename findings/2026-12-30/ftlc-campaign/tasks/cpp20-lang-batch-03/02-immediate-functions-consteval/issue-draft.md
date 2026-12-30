# issue draft · consteval (immediate) function: taking its address accepted (should be ill-formed)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic
**Flags**: `-std=c++20 -O0`

**Minimal reproducer** (`min_consteval_addr.cpp`):
```cpp
// minimal repro: taking the address of an immediate (consteval) function is ill-formed
// ISO C++20 [expr.prim.id]/3.4 (an id-expression naming an immediate function is only allowed
// as part of a call to it that produces a constant expression) / [dcl.constexpr]
consteval int sq(int x) { return x * x; }
int main() { auto p = &sq; (void)p; return 0; }
```
Command: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 min_consteval_addr.cpp -o /tmp/x; echo $?`

**Expected (gcc 16.2.0 / clang 23.1.7)**: gcc 16.2.0: error: taking address of an immediate function 'consteval int sq(int)' (cc=1); clang 23.1.7: error: cannot take address of consteval function 'sq' outside of an immediate invocation (cc=1)

**Got (ftlc 0.5.5)**: ftlc 0.5.5: cc=0, no diagnostic, binary runs rc=0

**Standard / cppreference citation**: ISO C++20 [expr.prim.id]/3.4 (id-expression naming an immediate function allowed only as the postfix-expression of an immediate invocation) + [dcl.constexpr]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/immediate_function.html / consteval.html

**ftlc source location hint**: src/front/sema_exprs.cpp immediate_call() (line ~354) gates a consteval call but there is no check on taking the address of a consteval function in the unary-& path.

**Dedup search** (see dedup-search.txt): GitHub search repo:rysana-os/ftlc (2026-12-30): `P1073R3` 0; `immediate+function` 5 hits (#1225 P2564R3 consteval propagation — different: address of escalated constexpr, not consteval immediate function; #360 closed consteval non-constant call; #701 FTM); `consteval+address` 8 hits (#1225/#369/#1120/#368/#215 unrelated); `consteval+pointer` 5 hits (all unrelated); `P1073` 0. Search first page miss on `immediate+invocation`/`consteval+pointer` due to rate limit retried (rate-limited query logged null → re-run yielded only unrelated). No duplicate found.
