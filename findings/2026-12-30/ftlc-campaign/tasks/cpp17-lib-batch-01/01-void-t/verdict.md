# 01-void-t — 支持

**Feature**: std::void_t (FTM)* — N3911
**Why introduced**: A void alias template that collapses any well-formed type list to void, so SFINAE detection idioms (has_member<T, void_t<...>>) work with a single defaulted void parameter instead of one helper alias per test.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/void_t.html — "std::void_t" (since C++17; alias template mapping any pack of types to void; has_member / has_all_members detection example).

## 穿透性用例 (case.cpp)
- `void_t<>`, `void_t<int,double,int>` and nested `void_t<void_t<int>>` all collapse to void;
- detection of a member type (`typename T::type`), of an expression (`decltype(++declval<T&>())`) and of a subscript expression;
- partial-specialization dispatch: primary `engine<T,(void)>` vs `engine<T, void_t<typename T::value_type>>` selects container/generic.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `44202afd8fbcf26f6a4d247b3b6beee2` |

Stdout (all three): `void_t ok has_type=1/0/0 has_inc=1/1/0 has_sub=1/0 engine=generic/container/container`

**Verdict: 支持** — cppreference example semantics reproduced exactly: void_t collapses its pack, member/expression detection flips true/false as expected, partial specialization dispatch chooses container for vector/string and generic for int. All three compilers identical (md5 44202afd8fbcf26f6a4d247b3b6beee2).
