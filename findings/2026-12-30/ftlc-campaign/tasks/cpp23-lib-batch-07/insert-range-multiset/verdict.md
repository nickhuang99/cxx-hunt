# insert-range-multiset — 判定: 支持

**特性**：insert_range（container/multiset/insert_range）｜ **paper**：P1206R7｜ cppreference: `cppreference en/cpp/container/multiset/insert_range.html (example)`。
**为什么引入**：cppreference example: multiset::insert_range with initializer_list and vector ranges。
**用例（穿透性）**：multiset{1,3,2,4}.insert_range({-1,3,-2,3}) -> size 8, order -2 -1 1 2 3 3 3 4; insert_range(vector{0,0}) -> count(0)=2。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 5603f09de3e4c33ad14ae1ae5f79a000 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 5603f09de3e4c33ad14ae1ae5f79a000 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 5603f09de3e4c33ad14ae1ae5f79a000 |

**备注**：__cpp_lib_containers_ranges undefined in ftlc (known #701).
**判定：支持**
