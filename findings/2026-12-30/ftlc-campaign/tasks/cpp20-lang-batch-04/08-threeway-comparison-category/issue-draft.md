# Issue draft (candidate bug — HP 须复现后才提)

**Title**: `C++20: a class defining only operator< gets synthesized operator> / operator<= / operator>= (should be ill-formed)`

**Version**: ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8)
**Command**: `FTLC_NOCACHE=1 ftlc -std=c++20 -O0 repro_min.cpp -o out`

**Standard**: ISO C++20 [over.match.oper]/3.4.2 — rewritten candidates for relational operators are a reversed-parameter synthesized candidate **for each non-rewritten candidate for the expression y <=> x** (i.e. from `operator<=>` only). `operator<` does not synthesize `>`, `<=`, `>=`. cppreference local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/default_comparisons.html ("Synthesizing three-way comparison") + compiler_support/20.html P1186R3. ISO draft local: /mnt/sda3/diabloforum/cxx-2026-12-02/over.match.oper.html §3.4.2.

**Dedup**: see `dedup-search.txt` — GitHub searches (`operator> rewritten`, `operator< synthesize`, `relational operator synthesized`, `rewritten candidate`) total 0–4 unrelated hits; snapshot 1274 issues has 0 P1186 hits; no duplicate.

## repro_min.cpp
```cpp
struct A { int v; bool operator<(const A& o) const { return v < o.v; } };
int main(){ A a{2}, b{1}; return a > b; }
```

**Expected (gcc 16.2.0)**: `error: no match for 'operator>' (operand types are 'A' and 'A')`
**Expected (clang 23.1.7)**: `error: invalid operands to binary expression ('A' and 'A')`
**Got (ftlc 0.5.5)**: compiles rc=0; runs and prints/returns 1 (it computes `b < a`).

## Wider probe (all accepted by ftlc, rejected by gcc=clang)
- `a >= b` and `a <= b` with only `operator<` defined → ftlc cc=0 (run output `1 1 0` for `a=2,b=1`).
- namespace-scope class `N::A` with `operator<` → `a > b` ftlc cc=0.
- Also reproduced under `-std=c++11` and `-std=c++17` on ftlc (always accepted).
- Counter-check: `a == b` with only `operator<` → ftlc correctly rejects ("invalid operands 'A' and 'A' to binary 'operator=='"), so the bug is specific to relational rewritten-candidate synthesis from `operator<`.
- Positive side (P1186R3 proper): defaulted `<=>` with explicit return type `std::strong_ordering`/`weak_ordering`/`partial_ordering` all match gcc=clang (`case.cpp` md5 71df3a51fc33d6b1623f87a88fea0011).
