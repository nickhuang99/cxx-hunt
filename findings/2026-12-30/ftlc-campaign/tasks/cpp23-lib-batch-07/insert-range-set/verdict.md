# insert-range-set — 判定: 支持

**特性**：insert_range（container/set/insert_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/set/insert_range.html (example)`。
**为什么引入**：cppreference example: set::insert_range with an initializer_list range (void return)。
**用例（穿透性）**：set{1,3,2,4}.insert_range({-1,3,-2}) -> size 6, order -2 -1 1 2 3 4; insert_range into empty set -> size 3 back=-2。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d66fab78759ddef2e5411390b120561e |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | d66fab78759ddef2e5411390b120561e |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | d66fab78759ddef2e5411390b120561e |

**备注**：__cpp_lib_containers_ranges undefined in ftlc (known #701).
**判定：支持**
