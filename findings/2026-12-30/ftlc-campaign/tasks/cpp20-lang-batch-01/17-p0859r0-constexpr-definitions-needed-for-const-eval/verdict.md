# 17-p0859r0-constexpr-definitions-needed-for-const-eval — 支持

**Feature**: DR11: Specify when constexpr function definitions are needed for constant evaluation (FTM)* — P0859R0 — ISO C++20 [dcl.constexpr], [expr.const.defns] "needed for constant evaluation"
**Why introduced**: P0859R0 defines exactly when a constexpr function/variable must be defined for a constant evaluation (when it is "needed for constant evaluation" — named by a potentially-constant-evaluated expression) instead of the older "when it is odr-used" wording, so `constexpr int f(...)` used only in constant context requires the definition.
**Local sources**: /mnt/sda3/diabloforum/cxx-2026-12-02/expr.const.defns.html ("A function or variable is needed for constant evaluation if it is ... a constexpr function that is named by an expression that is potentially constant-evaluated"); feature_test.html: __cpp_constexpr_in_decltype 201711L (C++20) (DR11) P0859R0

## 穿透性用例 (case.cpp)
- constexpr int f(int) used as array bound `int arr[f(3)]`, constexpr function template tf(T) used in a static constexpr member initializer S::v, constexpr int k = f(21)

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `87b3d9534984b447e903b56cec7f657a` |

Stdout (all three identical): `arr=24 v=5 k=42\n`

FTM: __cpp_constexpr_in_decltype: ftlc UNDEFINED, gcc/clang 201711L (undefined FTM → known #701 class, not re-reported)

**Verdict: 支持** — positive use agrees byte-for-byte across the three compilers (md5 87b3d9534984b447e903b56cec7f657a).