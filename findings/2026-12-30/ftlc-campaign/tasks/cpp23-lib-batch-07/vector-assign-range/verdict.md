# vector-assign-range — 判定: 支持

**特性**：vector::assign_range（container/vector/assign_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/vector/assign_range.html (example)`。
**为什么引入**：cppreference example: replace vector contents from a range (assign_range)。
**用例（穿透性）**：vector{3,1,4}.assign_range(list{2,7,1}) -> ranges::equal=1, size 3, order 2 7 1; assign_range into empty vector -> size 3。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3d278ef845491f2f227caf65acfbe221 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 3d278ef845491f2f227caf65acfbe221 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 3d278ef845491f2f227caf65acfbe221 |

**备注**：__cpp_lib_containers_ranges undefined in ftlc (known #701).
**判定：支持**
