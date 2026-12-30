# sorted-equivalent — 判定: 支持

**特性**：sorted_equivalentsorted_equivalent_t（container/sorted_equivalent）｜ **paper**：P0429R9/P1222R4｜ cppreference: `cppreference en/cpp/container/sorted_equivalent.html; draft [flat.map.syn] sorted_equivalent_t`。
**为什么引入**：disambiguation tag telling flat containers the input is sorted (duplicates allowed), skipping the sort。
**用例（穿透性）**：flat_multiset<int>(std::sorted_equivalent, vector{1,2,2,3}) -> size 4 count(2)=2; flat_set<int>(std::sorted_unique, {1,2,3}) -> size 3; type asserts: sorted_equivalent_t != sorted_unique_t, decltype(sorted_equivalent) is const sorted_equivalent_t。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f2cd50833e73d9af5547ea8331f59e10 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | f2cd50833e73d9af5547ea8331f59e10 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | f2cd50833e73d9af5547ea8331f59e10 |

**备注**：
**判定：支持**
