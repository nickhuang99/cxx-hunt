# 18-p0479r5-likely-unlikely — 支持

**Feature**: Attributes [[likely]] and [[unlikely]] — P0479R5 — ISO C++20 [dcl.attr.likelihood]
**Why introduced**: standard spelling for branch-prediction hints (`[[likely]]` / `[[unlikely]]`) on statements and labels, replacing compiler-specific `__builtin_expect`.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/likely.html (Syntax/Explanation: applies to labels and statements other than declaration-statements; may not be simultaneously applied to the same label or statement)

## 穿透性用例 (case.cpp)
- [[likely]] on an if-branch return and switch-case statement, [[unlikely]] on the else branch / a case label; both in a small loop (no runtime change expected, all three agree)

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `2dbb5588c1261c3d4f7ab8975ff1c71e` |

Stdout (all three identical): `s=92\n`

Negative: neg_both.cpp (both [[likely]] and [[unlikely]] on one statement) and neg_likely_on_declaration.cpp ([[likely]] on a declaration statement): clang rejects (1/1), gcc only warns and cc=0, ftlc cc=0 — gcc=ftlc!=clang so NOT DIFF (recorded as note).

FTM: __cpp_likely: UNDEFINED in all three (no compiler defines it; not a bug)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 2dbb5588c1261c3d4f7ab8975ff1c71e); edge/non-DIFF notes recorded above.