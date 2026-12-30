# 14-as-const — 支持

**Feature**: std::as_const (FTM)* — P0007R1
**Why introduced**: Produces a const lvalue reference to its argument without changing its value category, so overloading on const/non-const members can be selected (e.g. avoiding a copy in a range-based for over a non-const container).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/as_const.html — std::as_const (since C++17): template<class T> constexpr std::add_const_t<T>& as_const(T& t) noexcept; deleted for rvalues.

## 穿透性用例 (case.cpp)
- decltype(std::as_const(x)) is const int& (reference preserved, const added, idempotent on a const lvalue); noexcept;
- const-overload selection: S::f() vs S::f() const -> as_const(s).f() picks 2;
- as_const(str) is const std::string& and prints; as_const(x) is a reference (later x=10 visible through ref);

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `839d3dfa4970e1abb98b076a6eefc0fa` |

Stdout (all three): `as_const=1/2/1 str=abc int=5|ref_sees=10 (as_const is a reference)`

**Verdict: 支持** — Return type (const T&, reference preserved), noexcept, const-overload dispatch and aliasing behavior identical on all three (md5 839d3dfa4970e1abb98b076a6eefc0fa).
