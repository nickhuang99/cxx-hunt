# 04-init-capture — 支持

**Feature**: Initialized/generalized lambda captures (init-capture) (FTM) — N3648 — ISO C++14 [expr.prim.lambda]
**Why introduced**: allow `[x = expr]` capture initializers so lambdas can move-capture move-only objects and capture computed values; FTM `__cpp_init_captures=201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html` (init-capture: acts as variable declared with `auto` and the initializer).

## 穿透性用例 (case.cpp)
`[y = x + 1]`, reference init-capture `[&z = x]`, move-only `[p = std::unique_ptr<int>(new int(7))]`, array copy `[a = arr]`, string literal pointer `[s = "abc"]`, moved int `[m = std::move(v)]`, init-capture + generic lambda `[k = 3](auto a, auto b)`, nested lambda using outer init-capture, `[self = *this]` member capture.
Negatives: `neg_ref_temp.cpp` (`[&r = 42]` must be ill-formed), probe `probe_dup_capture.cpp` (duplicate init-capture name: clang and ftlc reject; gcc 16.2.0 only warns and compiles → gcc≠clang, not a DIFF).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `152a8f149a094bdb7966859b44737f97` |
| neg_ref_temp.cpp | 1 | 1 | 1 | all reject |
| probe_dup_capture.cpp | 0/1 | 1 | 1 | gcc differs (recorded, not DIFF) |

Stdout (all three): `l1=11 l2=15 e=20 l3=7 l4=3 l5=b l6=8 l7=6 l8=5 l9=15`.

**Verdict: 支持**.
