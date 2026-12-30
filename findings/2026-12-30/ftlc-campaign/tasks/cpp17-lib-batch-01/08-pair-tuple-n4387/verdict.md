# 08-pair-tuple-n4387 — DIFF

**Feature**: Improving std::pair and std::tuple — N4387
**Why introduced**: N4387 repairs the converting-constructor rules of std::pair/std::tuple and defines the exact implicit/explicit and SFINAE constraints for converting pair<U,V> -> pair<T1,T2>, pair -> tuple and tuple -> tuple, so wrapper types and movable-only elements work in the expected cases.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/pair/pair.html, /utility/tuple/tuple.html (C++17: templated pair converting ctor and tuple converting ctor, piecewise_construct, U1/U2 SFINAE). ISO C++17 [pair.astuple]/[tuple.helper] — note: std::pair constructible from std::tuple is NOT C++17; that constructor is C++23 P2321R2.

## 穿透性用例 (case.cpp)
- positive: converting pair<U,V> -> pair<T1,T2>, pair<U,V> -> tuple<T2,T1>, tuple<U,V> -> tuple<T1,T2>, move-only pair (unique_ptr) converted to pair and tuple, piecewise_construct pair, implicit copy-init tuple from make_pair;
- negative: tuple -> pair constructor must NOT be available in C++17 (added only in C++23 P2321R2) — checked in neg_is_constructible.cpp and min_tuple_to_pair.cpp.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `dff2c6907c319b68b8108c9d1be37c6a` |
| min_tuple_to_pair.cpp | 1/NA | 1/NA | 0/0 | NA |
| neg_is_constructible.cpp | 0/0 | 0/0 | 1/NA | NA |

Stdout (all three): `p2=1/hi t1=1/hi t2=1/hi t4=2/3 p6=77/1 t6=88/2 p7=xxx/yy t7=9/8`

**Verdict: DIFF** — The positive N4387 surface (converting pair/tuple constructors, move-only elements, piecewise) agrees on all three (md5 dff2c6907c319b68b8108c9d1be37c6a). BUT under -std=c++17 ftlc accepts std::pair<int,std::string> construction from std::tuple<int,std::string> (and reports is_constructible< pair<int,int>, tuple<int,int> >::value == true), while gcc 16.2.0 and clang 23.1.7 both reject. That constructor is a C++23 (P2321R2) addition, so under -std=c++17 it is an ill-formed program that ftlc accepts — DIFF (ftlc accepts, gcc=clang reject). Minimal repro min_tuple_to_pair.cpp; trait form neg_is_constructible.cpp. See issue-draft.md + dedup-search.txt.
