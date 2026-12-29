# issue-draft (secondary finding): static_assert inside constexpr function containing `goto` is only warned, not enforced — ftlc accepts code gcc/clang reject

Version: ftlc 0.5.5 (x64-linux), source tree HEAD 04df8fc49ed8
Standard: `-std=c++23 -O0`

## Symptom
`extra_unchecked_static_assert.cpp`:
```cpp
constexpr int f(int x) { int r = 0; if (x) goto out; r = 5; out: return r; }
static_assert(f(1) == 0);
int main() { return f(1); }
```
- gcc 16.2.0: error: non-constant condition for static assertion (rc=1)
- clang 23.1.7: error: static assertion expression is not an integral constant expression (rc=1)
- ftlc 0.5.5: `warning: static assertion not checked: FTLC cannot evaluate 'f(1) == 0' [-Wstatic-assert-unchecked]`, rc=0 (program exits 0, i.e. built as if the assertion were true).

Note: this is NOT the P2448R2 feature itself (the feature case passes three-way, see verdict.md).
It is a general static_assert enforcement gap: an unevaluable constant expression in
static_assert becomes a warning instead of an error. Same behaviour under `-std=c++20`
(where gcc even rejects `goto` in constexpr function outright).
In a related valid case (`goto_constexpr2.cpp`: `constexpr int f(int x){ if(x) goto out; return 5; out: return 0; } constexpr int v = f(0);`)
all three compilers agree (rc=0, run rc=5).

## Expected
static_assert with a non-constant expression must be ill-formed (gcc/clang behaviour).

## Dedup
GitHub search (repo:rysana-os/ftlc) `static assertion not checked` / `static-assert-unchecked` — not searched in this round (rate budget); to be checked by HP before filing. Keyword: `-Wstatic-assert-unchecked`.
