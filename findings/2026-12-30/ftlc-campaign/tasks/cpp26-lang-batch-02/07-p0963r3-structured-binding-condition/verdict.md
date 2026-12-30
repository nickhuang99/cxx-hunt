# 07-p0963r3-structured-binding-condition — DIFF (valid program rejected by ftlc)

**Feature**: Structured binding declaration as a condition — P0963R3 — ISO C++26 [stmt.pre]/4-6, [dcl.struct.bind]/4
**Why introduced**: `if (auto [ok, v] = f())` — the structured binding declaration itself is the condition (decision variable = the introduced e); C++17 only allowed a structured binding in an init-statement (`if (auto [a,b] = e; ...)`).
**Local sources**: cppreference `language/if.html` (init-statement may be a structured binding declaration), ISO draft `stmt.pre.html` ("If a structured-binding-declaration appears in a condition, the condition is a structured binding declaration"), `dcl.struct.bind.html`/4 ("the decision variable of the condition is e").
**FTM**: `__cpp_structured_bindings` — gcc/clang 202411L, ftlc 201606L (known #701).

## 穿透性用例 (case.cpp + min + neg)
- `R r{true, 7}; if (auto [ok, v] = r) std::printf("cond %d\n", v);` with `R` having `operator bool()`; plus the C++17 init-statement form (`if (auto [ok, v] = p; ok)`) which is NOT the new feature (it must keep working).
- `R` contextually convertible to bool, so gcc & clang compile and run: `init-stmt 5|cond 7|` md5 `abe83cfcaebcc877b7d13fb6bda0f1b8`.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | **1** | gcc/clang `init-stmt 5\|cond 7\|`; **ftlc cc=1** `error: use of undeclared identifier 'ok'` (treats `if (auto [ok, v] = r)` as a C++17 if-with-declaration? no — the name is not introduced) |
| min_condition.cpp | 0 | 0 | **1** | gcc/clang rc=0; ftlc cc=1 |
| neg_condition.cpp (`std::pair` not bool-convertible) | 1 | 1 | 1 | all reject (ftlc for the wrong reason: undeclared 'ok' — same message as the valid case!) |
| neg_array_condition.cpp | 1 | 1 | 1 | all reject |

**DIFF**: `if (auto [ok, v] = r)` (declaration in condition) is not supported by ftlc — the identifiers are not introduced → `error: use of undeclared identifier 'ok'` on valid code. Same error appears on the ill-formed neg case so ftlc's diagnostic is coincidental (it never parses the feature at all). cppreference compiler support table: **clang 6 (partial)**, gcc 15 — `main` in `case.cpp` demonstrates the feature works on gcc/clang.
- dedup: `dedup-search.txt` ("structured binding condition" total=0; "P0963" total=0).
**Verdict: DIFF** → `issue-draft.md`, min_condition.cpp.
