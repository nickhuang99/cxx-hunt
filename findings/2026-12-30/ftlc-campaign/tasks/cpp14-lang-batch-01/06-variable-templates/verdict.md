# 06-variable-templates — 支持

**Feature**: Variable templates (FTM) — N3651 — ISO C++14 [temp] / [temp.var]
**Why introduced**: parameterize a variable by a template parameter (`pi<T>`); FTM `__cpp_variable_templates=201304L`.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/variable_template.html`.

## 穿透性用例 (case.cpp)
Namespace-scope `constexpr T pi = T(...)`, explicit specialization `pi<double> = 3.0`, non-constexpr `zero<T>`, `default_value<T>`, non-const `global<T>`, static member variable template `S::scale<T>`, nested `Box<T>::dim`, constexpr function template `square<T>`, `static_assert` on all values.
Negatives: `neg_no_args.cpp` (naming `pi` without template args), `neg_too_many.cpp` (`pi<int,int>`).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `46469e8835f58a4cc67a82bcd061f813` |
| neg_no_args.cpp | 1 | 1 | 1 | all reject |
| neg_too_many.cpp | 1 | 1 | 1 | all reject |

Stdout (all three): `zero=0 global=1 pi=3.0 pi_f=3.142 scale=2 dim=3.0 sq=25`.

**Verdict: 支持**.
