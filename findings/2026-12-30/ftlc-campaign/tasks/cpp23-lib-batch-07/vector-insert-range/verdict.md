# vector-insert-range — 判定: 支持

**特性**：vector::insert_range（container/vector/insert_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/vector/insert_range.html (example)`。
**为什么引入**：cppreference example: insert a range into the middle of a vector, returns iterator to first inserted element。
**用例（穿透性）**：vector{1,2,3,4}.insert_range(next(begin,2), list{-1,-2,-3}) -> ret=-1, size 7, order 1 2 -1 -2 -3 3 4; empty range returns begin()。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | efe0439fe0d4848aa7f6435c0b58d7da |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | efe0439fe0d4848aa7f6435c0b58d7da |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | efe0439fe0d4848aa7f6435c0b58d7da |

**备注**：__cpp_lib_containers_ranges undefined in ftlc (known #701).
**判定：支持**
