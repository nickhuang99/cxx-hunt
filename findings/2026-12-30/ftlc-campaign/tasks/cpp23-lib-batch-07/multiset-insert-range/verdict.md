# multiset-insert-range — 判定: 支持

**特性**：multiset::insert_range（container/multiset/insert_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/multiset/insert_range.html`。
**为什么引入**：ranges-aware insertion into multiset (duplicates preserved)。
**用例（穿透性）**：multiset{1,3}.insert_range(vector{3,2,3,1}) -> size 6, count(1)=2 count(3)=3, order 1 1 2 3 3 3。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4bb0a1199ab47f5a15b48daa351cb9e5 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 4bb0a1199ab47f5a15b48daa351cb9e5 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 4bb0a1199ab47f5a15b48daa351cb9e5 |

**备注**：__cpp_lib_containers_ranges undefined in ftlc (known #701).
**判定：支持**
