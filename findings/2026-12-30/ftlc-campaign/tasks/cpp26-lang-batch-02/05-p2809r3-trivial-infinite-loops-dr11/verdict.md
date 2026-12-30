# 05-p2809r3-trivial-infinite-loops-dr11 — 支持

**Feature**: DR11: Trivial infinite loops are not undefined behavior — P2809R3 — ISO C++26 [intro.progress]
**Why introduced**: forward-progress wording previously made any non-terminating loop without observable behaviour UB; C++26 makes *trivial* infinite loops (empty body / constant-expression condition) NOT UB while non-trivial ones remain UB.
**Local sources**: cppreference `language/while.html` ("the behavior is undefined if a loop that is not a trivial infinite loop (since C++26) without observable behaviour does not terminate"), `language/ub.html` (fermat example).

## 穿透性用例 (case.cpp + edge + neg)
- `while (true)`, `for (;;)`, `do ... while (true)` finishing via return; `constexpr` loop with exit; non-trivial bounded loop.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out `7 4 2 3`, md5 `4eb0dd5343aceec2c97a83efa343ad46` |
| edge_nontrivial_loop.cpp | 0 | 0 | 0 | same out `5`, md5 `1dcca23355272056f04fe8bf20edfce0` |
| neg_constexpr_inf.cpp (`constexpr` while(true){} then static_assert) | 1 | 1 | 1 | all reject (constant-eval never finishes) |

**Verdict: 支持** — all three agree.
