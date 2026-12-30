# flat-multimap — 判定: 支持

**特性**：flat_multimap（container/flat_multimap）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_multimap.html; draft [flat.multimap]`。
**为什么引入**：sorted contiguous key-value adaptor allowing duplicate keys。
**用例（穿透性）**：flat_multimap{{1,10},{1,11},{2,20}} + insert({2,21}) + emplace(1,12) -> size 5, count(1)=3 count(2)=2, equal_range(1) yields 10 11 12, keys sorted。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 2f9eae8c70501911535f25e7f4a01baf |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 2f9eae8c70501911535f25e7f4a01baf |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 2f9eae8c70501911535f25e7f4a01baf |

**备注**：__cpp_lib_flat_map undefined in ftlc (known #701).
**判定：支持**
