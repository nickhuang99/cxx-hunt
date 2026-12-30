# 12-p0614r1-init-statements-range-for — DIFF

**Feature**: init-statements for range-based for — P0614R1 — ISO C++20 [stmt.ranged]
**Why introduced**: a range-based for loop can now have an init-statement `for (int i = 0; auto x : v)` (same as if/switch init from C++17) to scope a helper variable to exactly the loop.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/range-for.html (init-statement since C++20); ISO [stmt.ranged]/1 "for ( init-statement opt for-range-declaration : for-range-initializer ) statement"

## 穿透性用例 (case.cpp)
- for (int i = 0; auto x : v) accumulating x + i; init-statement with a scoped object whose destructor fires after the loop; continue in the loop body with an init-statement index

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `864cdc71e42dd650a90f69f887c24c08` |

Stdout (all three identical): `sum=63\n10 20 30 dtor 1\n\ni=0 x=10\n`

## DIFF — negative (ill-formed) case accepted by ftlc
min_redeclaration.cpp: `for (int x = 0; int x : v)` — the for-range-declaration redeclares the init-statement variable in the same scope; equivalent to `{ int x = 0; ... for-range-declaration x = *begin; ... }` ([stmt.ranged]/1) so it is a redeclaration, ill-formed. gcc: "redeclaration of 'int x'", clang: "redefinition of 'x'"; ftlc accepts cc=0 and the program runs rc=0.

FTM: (no FTM macro for P0614R1)

**Verdict: DIFF** — positive feature use agrees byte-for-byte (md5 864cdc71e42dd650a90f69f887c24c08); the ill-formed edge case is accepted by ftlc while gcc=clang reject → candidate bug, see `issue-draft.md`, `min_*.cpp`, `dedup-search.txt`.