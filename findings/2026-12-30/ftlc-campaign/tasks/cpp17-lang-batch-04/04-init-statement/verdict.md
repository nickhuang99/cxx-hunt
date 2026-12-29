# 04-init-statement — 支持

**Feature**: Init-statements for if and switch — P0305R1 — ISO C++17 [stmt.if]/[stmt.switch]
**Why introduced**: confine a variable to the controlling statement (`if (auto it = m.find(k); it != m.end())`) and run a setup expression whose scope ends with the statement.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/if.html` (init-statement grammar; "names declared by the init-statement ... are in the same scope" as both statements); `switch.html`.

## 穿透性用例 (case.cpp)
- declaration init-statement (visible in condition and branch), expression init-statement (`calls = 10`), switch init-statement (`switch (int s = next(); s)`), the if-with-initializer vector begin idiom, a side-effecting RAII object whose destructor runs at end of the if (`lock 3 / using_lock 3 / unlock 3 / after_if`), shadowing an outer name (inner 5 / outer 100), structured-binding as init-statement (`auto [lo,hi] = pr`), else branch sharing the init scope.
Negative `neg_out_of_scope.cpp`: the init-statement name is not visible after the if.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `9f68ce5b1b99ceff4d11e9ac63d46b94` |
| neg_out_of_scope.cpp | 1 | 1 | 1 | all reject (`scoped` not declared) |

Stdout (all three): `if_decl 1 / if_expr calls=10 / switch_default / vector_first 1 / lock 3 / using_lock 3 / unlock 3 / after_if / shadow_inner 5 / shadow_outer 100 / sb_init 4 9 / else_sees 0`.

**Verdict: 支持**
