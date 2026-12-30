# 03-p3106r1-brace-elision-dr98 — 支持

**Feature**: DR98: Clarifying rules for brace elision in aggregate initialization — P3106R1 / CWG 2149 — ISO [dcl.init.aggr]
**Why introduced**: it was unclear whether brace elision applies during array-size deduction (`Y y[] = {1,2,3,4,5,6}` with a struct element) — DR makes it applicable (retroactive to C++98).
**Local sources**: cppreference `language/aggregate_initialization.html` (DR table `CWG 2149 (P3106R1)` + "Arrays with unknown bounds" example `Y y[] = {1,2,3,4,5,6}`), ISO draft `dcl.init.aggr.html`.

## 穿透性用例 (case.cpp + edge/neg)
- `Y y[] = {1..6}` (3-elem struct) → 2 elements; `int yy[][2] = {1,2,3,4}` → 2 rows; `char s[][4] = {"ab","cd"}`; `A a2[][2]` partial-braced 2D; `B bb = {1,2,3,4,5}` (member flexible array with parenthesised init in a global init — brace elision into a trailing unknown-bound member array).

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `141dd13bdd8ea845e642b02c7b3359f0` (`2 4 6 2 4 2 ab cd 4 6`) |
| edge_empty_unknown.cpp (`int z[] = {}`) | 0 | 0 | 0 | same out (gcc/clang/ftlc accept empty init — gcc/clang 0; strictly the cppref note says "cannot be initialized with {}", all 3 extension accept, not a DIFF) |
| neg_incomplete_member_array.cpp (`sizeof(b.b)`) | 1 | 1 | 1 | all reject (incomplete `A[]`) |

**Verdict: 支持** — brace elision + array size deduction works identically on all three; the negative is rejected by all three.
