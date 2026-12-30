# 19-constexpr-iterator — 支持

**Feature**: ConstexprIterator requirements (FTM)* (FTM)* — P0858R0
**Why introduced**: P0858R0 relaxes the iterator requirements so iterators (and the containers/algorithms using them) can be used in constant expressions, i.e. constexpr iteration over std::array / std::string_view.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html

## 穿透性用例
- `case.cpp`: constexpr loops over std::array<int,4>::iterator (begin/end/++/*) and std::string_view::iterator; both evaluated at compile time and printed (arr=10, sv=294).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `arr=10 sv=294`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
