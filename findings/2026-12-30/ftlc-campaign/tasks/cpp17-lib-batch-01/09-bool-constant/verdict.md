# 09-bool-constant — 支持

**Feature**: std::bool_constant (FTM)* — N4389
**Why introduced**: A shorthand alias for std::integral_constant<bool, B> so metaprogramming that needs a compile-time boolean type (std::true_type/false_type-like, usable in conditional_t and partial specialization) stops spelling integral_constant<bool, ...>.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/integral_constant.html — std::bool_constant (since C++17, alias for integral_constant<bool, B>); std::true_type/std::false_type are bool_constant<true>/<false>.

## 穿透性用例 (case.cpp)
- std::bool_constant<true> is the same type as std::integral_constant<bool,true>, std::true_type and std::false_type;
- value/constexpr/noexcept/convertibility-to-bool, is_base_of with std::true_type and with a standard trait (is_copy_constructible<A>);
- usable as a condition source: conditional_t<bool_constant<true>::value,int,long> and partial specialization pick<...>::f();

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `4957cb98b9036acb4d49bf6d8024d6cd` |

Stdout (all three): `bool_constant true=1 false=0 types=1/1/1 conv=1 traits=1 it=1/0 pick=yes/no`

**Verdict: 支持** — bool_constant is the true_type/false_type alias, usable in constexpr conditions and partial specialization; identical on all three (md5 4957cb98b9036acb4d49bf6d8024d6cd).
