# 03-size-empty-data — 支持

**Feature**: std::size(), std::empty() and std::data() (FTM)* — N4280
**Why introduced**: Non-member accessors that unify container access across built-in arrays, std::array, containers and std::initializer_list, so generic code can ask for size/emptiness/pointer storage without member-name assumptions.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/size.html, /iterator/empty.html, /iterator/data.html — std::size (array overload: extent; container: c.size(); initializer_list), std::empty (array: false; container: c.empty(); initializer_list), std::data (array: decay; container: c.data()).

## 穿透性用例 (case.cpp)
- built-in arrays (mutable and const: std::data returns int*/const int*), std::vector, empty vector, std::array, std::string, std::map, std::list (empty() only: list has no size() override to test), std::initializer_list;
- noexcept guarantees on size/empty/data and decltype checks (size_t, int*, const int*).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `18c63e6b6232d0898ae55d70762251ea` |

Stdout (all three): `carr=4/0 carr_data=3 ccarr=3/0 v=3/0 ve=0/1 a=2/8 s=5/0 m=2/0 l=0/1 il=5 dvc=1`

**Verdict: 支持** — Array/container/initializer_list overloads, return types, noexcept and values all match; byte-identical output (md5 18c63e6b6232d0898ae55d70762251ea). (Note: std::size on std::forward_list is correctly rejected by all three — forward_list has no .size() — and was not part of the accepted case.)
