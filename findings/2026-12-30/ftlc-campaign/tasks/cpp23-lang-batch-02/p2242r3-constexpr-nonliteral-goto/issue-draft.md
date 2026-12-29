# issue draft · P2242R3 constexpr non-literal variable accepted in constant expression (ftlc is lax)

**Version**: ftlc 0.5.5 (x64-linux); source HEAD 04df8fc49ed8
**Host**: Linux 5.15.0-185-generic

**Summary**: ftlc accepts a `constexpr` function with a non-literal local variable called in a
constant expression (`constexpr int x = bad();`), and its `static_assert` counterpart is already
issue **#888/#925** (incomplete evaluation becomes a warning).

```cpp
struct NonLit { NonLit() : v(42) {} ~NonLit() {} int v; };
constexpr int bad() { NonLit n; return n.v; }
constexpr int x = bad();     // gcc/clang reject; ftlc 0.5.5 cc=0
int main() { return x == 42 ? 0 : 1; }
```

**Expected** (gcc 16.2.0 / clang 23.1.7, `-std=c++23 -O0`):
- gcc: `error: 'constexpr int bad()' called in a constant expression`
- clang: `error: constexpr variable 'x' must be initialized by a constant expression`

**Got** (ftlc 0.5.5, `-std=c++23 -O0`): compile rc=0, binary runs rc=0. Also at `-std=c++20`
(gcc/clang there say "non-literal type in constexpr function only available with -std=c++23").

**Related, already known**: `static_assert(f(1)==2)` where `f` contains a `goto` (C++23 P2242R3
definition is legal, but constant evaluation of the goto path is not a constant expression) gives
`warning: static assertion not checked: FTLC cannot evaluate ... [-Wstatic-assert-unchecked]`
and rc=0 — same family as #888 and #925; do NOT open a duplicate for that part.

**Dedup** (GitHub API, `repo:rysana-os/ftlc`, 2026-12-30): `non-literal` 3 hits (#644/#383/#701,
incidental); `constexpr+goto` 1 hit (#701 FTM); `static_assert+unchecked` 4 hits (#888/#925
same behaviour). No duplicate for the constexpr-variable part found (some later queries returned
None due to anonymous API rate limit — noted honestly).

**Repro files**: `neg_constexpr_nonlit_var.cpp`, `neg_static_assert_bad.cpp`, `neg_static_assert_goto.cpp`.
