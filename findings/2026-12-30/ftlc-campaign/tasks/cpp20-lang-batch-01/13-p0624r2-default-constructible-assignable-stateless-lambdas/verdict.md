# 13-p0624r2-default-constructible-assignable-stateless-lambdas — 支持

**Feature**: Default constructible and assignable stateless lambdas — P0624R2 — ISO C++20 [expr.prim.lambda.closure]
**Why introduced**: a capture-less lambda's closure type has a default constructor and a copy/move assignment operator since C++20 (before, the closure type was not default-constructible / assignable at all), letting a comparator be default-constructed or stored in a container.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html (closure type: default constructor for captureless lambdas since C++20)

## 穿透性用例 (case.cpp)
- decltype(l) l2; l2 = l; for a captureless lambda; T t; where T = decltype([]{ return 7; }); std::sort(v.begin(), v.end(), decltype([]{...}){}) default-constructed comparator; static_assert that a capturing lambda is NOT default-constructible

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `8fb7df4ce095678702a7a354c4c3ede8` |

Stdout (all three identical): `l2=42\nt=7\nv=321\ncap=1\n`

Negative: neg_default_ctor_capture.cpp: default-constructing a lambda type that has a capture → rejected by all three (1/1/1).

FTM: (no FTM macro for P0624R2)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 8fb7df4ce095678702a7a354c4c3ede8); negative cases rejected by all three.