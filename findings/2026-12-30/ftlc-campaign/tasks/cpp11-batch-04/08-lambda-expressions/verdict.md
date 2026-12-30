# 08-lambda-expressions — 支持

**Feature**: Lambda expressions (FTM)* — N2550 / N2658 / N2927 — ISO C++11 [expr.prim.lambda]
**Why introduced**: define an unnamed function object inline with captures (`[=]`, `[&]`, `this`), replacing hand-written functors for callbacks and STL algorithms; a capture-less lambda converts to a function pointer.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html`. FTM: `__cpp_lambdas=200907L` on all three.

## 穿透性用例
- `case.cpp`: by-value capture `[a,b]`, by-reference capture `[&s]` mutating an outer var, `mutable` lambda (`m1=11, m2=12`), explicit trailing return type, deduced return type, `std::sort` comparator, capture-less lambda → `int(*)(int)` function pointer passed to a function, lambda returning a lambda (`k(6)(7)=42`), capture of `this` inside a member (`Acc::add` → 105), `std::function` wrapper, `noexcept` lambda, `std::vector` sort.
- `edge_fnptr.cpp`: capture-less lambda converted to a function pointer and invoked through it; a capturing lambda called directly.
- `neg_const_capture.cpp`: `[x]() { return ++x; }` — by-value capture is const inside a non-mutable lambda; all three reject.
- `neg_undeclared_capture.cpp`: `[nonexistent]` capture of an undeclared name; all three reject.

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `71c3e2613aa7423c83cf99743bcb9851` |
| edge_fnptr.cpp | 0/0 | 0/0 | 0/0 | true, md5 `b111dc7e69597ea3491e1ce268171f55` |
| neg_const_capture.cpp | 1 | 1 | 1 | all reject |
| neg_undeclared_capture.cpp | 1 | 1 | 1 | all reject |

Stdout (all three, case.cpp): `add 13 sum 12 mut 11 12 ret 9 12 sort 5 4 3 2 1 fp 42 kk 42 stdf 1 acc 105 nf 42`.

**Verdict: 支持** — all lambda forms (captures, mutable, return type, function-pointer conversion, `this`, `std::function`, `noexcept`) agree byte-for-byte; both negative cases rejected by all three.
Note: probe of nested lambda ordering (`a += m + k; return a;` in nested captures) showed gcc-specific vs clang unspecified-eval-order divergence (gcc 6 3, clang 6 6, ftlc 6 3) — that is an evaluation-order UB probe, NOT part of the shipped case and NOT a DIFF.
