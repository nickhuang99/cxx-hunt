# 01-p0409r2-lambda-capture-eq-this — DIFF

**Feature**: Allow Lambda capture [=, this] — P0409R2 — ISO C++20 [expr.prim.lambda.capture]
**Why introduced**: `[=, this]` lets a lambda in a member function combine a by-copy default with an explicit `this` capture (and C++17 had to spell `[&, this]`/`[=, *this]`; the mixed default `[=]` + explicit `this` was an error pre-C++20).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html (capture list)

## 穿透性用例 (case.cpp)
- [=, this] in a non-static member function (calls this->x + x + 1), [this] copy-capture, &this->x pointer, plain [=] unchanged

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `53840f891930fdeafb06e302d3482714` |

Stdout (all three identical): `member=41 ptr=10\nplain=1\n`

## DIFF — negative (ill-formed) case accepted by ftlc
min_this_outside_member.cpp: `[=, this]` used in a NON-member function — ill-formed because `this` may only appear in a lambda capture-list within a non-static member function (gcc: "invalid use of 'this' in non-member function", clang: "'this' cannot be captured in this context"); ftlc accepts cc=0 and runs rc=1 (returns l()=1).

FTM: (no __cpp_ macro for P0409R2)

**Verdict: DIFF** — positive feature use agrees byte-for-byte (md5 53840f891930fdeafb06e302d3482714); the ill-formed edge case is accepted by ftlc while gcc=clang reject → candidate bug, see `issue-draft.md`, `min_*.cpp`, `dedup-search.txt`.