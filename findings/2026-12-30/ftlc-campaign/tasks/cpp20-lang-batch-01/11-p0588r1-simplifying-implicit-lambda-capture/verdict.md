# 11-p0588r1-simplifying-implicit-lambda-capture — 支持

**Feature**: DR11: Simplifying implicit lambda capture — P0588R1 — ISO C++20 [expr.prim.lambda.capture]
**Why introduced**: the rule for which entities an implicit capture captures was generalized: a variable named in the lambda body that is odr-used only in an unevaluated way (typeid/noexcept operand, or a discarded statement) is still implicitly captured instead of being an error.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/lambda.html (P0588R1 example: `auto l1 = [=] { f(x); };` captures x and calls #1; `auto ltid = [=] { typeid(x); };` captures x)

## 穿透性用例 (case.cpp)
- the cppreference example verbatim: overloaded f(int, const int(&)[2]) vs f(const int&, const int(&)[1]); l0=[] { f(x); } calls #1 without capturing; l1=[=]{ f(x); } captures x (P0588R1) and calls #1; typeid(y) and noexcept(y+1) implicitly captured

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `5f5ea2f435854e95c636369feb9ffb52` |

Stdout (all three identical): `l0/l1 ok\ng=1\nh=1\n`

FTM: (no FTM macro for P0588R1)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 5f5ea2f435854e95c636369feb9ffb52).