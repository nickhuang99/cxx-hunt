# 02-p0306r4p1042r1-va-opt — DIFF

**Feature**: __VA_OPT__ — P0306R4 P1042R1 — ISO C++20 [cpp.replace]
**Why introduced**: __VA_OPT__ expands its content only when the variadic argument pack is non-empty, so a macro can optionally emit a comma between fixed and variadic args without GNU ## extension tricks.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/ (feature_test.html lists __VA_OPT__ P0306R4 P1042R1); ISO [cpp.replace]

## 穿透性用例 (case.cpp)
- F(a, ...) -> f(a __VA_OPT__(,) __VA_ARGS__) with and without variadic args; G(...) g(0 __VA_OPT__(+ 10)); stringification #__VA_OPT__(x); arithmetic NUM(...) 0 __VA_OPT__(+ 1)

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `dd2da6b62b3b5ebf82fa7aa5b8f9680a` |

Stdout (all three identical): `r1=123 400\nr2=0 10\nstr=[][x]\nnum=0 1\n`

Negative: neg_va_opt_outside.cpp: __VA_OPT__ outside a macro replacement list — rejected by all three (1/1/1).

## DIFF — negative (ill-formed) case accepted by ftlc
min_nested_va_opt.cpp: nested `__VA_OPT__(__VA_OPT__(1))` — ill-formed per [cpp.replace] (a __VA_OPT__ replacement list shall not contain another __VA_OPT__); gcc: "'__VA_OPT__' may not appear in a '__VA_OPT__'", clang: "__VA_OPT__ cannot be nested within its own replacement tokens"; ftlc accepts cc=0 (macro expands to 1, program runs rc=1).

FTM: (no __cpp_ macro for __VA_OPT__)

**Verdict: DIFF** — positive feature use agrees byte-for-byte (md5 dd2da6b62b3b5ebf82fa7aa5b8f9680a); the ill-formed edge case is accepted by ftlc while gcc=clang reject → candidate bug, see `issue-draft.md`, `min_*.cpp`, `dedup-search.txt`.