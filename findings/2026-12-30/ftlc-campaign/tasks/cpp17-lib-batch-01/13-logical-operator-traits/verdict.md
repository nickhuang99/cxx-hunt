# 13-logical-operator-traits — 支持

**Feature**: Logical operator type traits (FTM)* — P0013R1
**Why introduced**: conjunction / disjunction / negation give variadic boolean composition of traits with short-circuiting (later traits are not instantiated once the answer is fixed), unlike std::conditional or hand-written && chains that force all operands to be well-formed.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/negation.html, /conjunction.html, /disjunction.html — since C++17; short-circuiting guarantees in the notes.

## 穿透性用例 (case.cpp)
- empty conjunction is true, empty disjunction is false, negation flips;
- short-circuiting proven with an ill-formed probe (typename T::nope): conjunction<false_type, ill_formed_for_void<int>> and disjunction<true_type, same> both compile and give false/true;
- conjunction/disjunction of a predicate (is_base_of<A,T>) with is_default_constructible; negation<...>::type is the negated trait;
- result is base_of integral_constant<bool, value>.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `f0bdc8ed598e9ec35f863d540fdf5d73` |

Stdout (all three): `conj=1 disj=1 neg=1 sc=0/1 n1=1/0`

**Verdict: 支持** — Short-circuiting (the ill-formed second operand is never instantiated), empty-pack values, negation::type and predicate composition all identical on all three (md5 f0bdc8ed598e9ec35f863d540fdf5d73).
