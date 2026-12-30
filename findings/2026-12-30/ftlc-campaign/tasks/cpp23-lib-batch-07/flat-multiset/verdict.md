# flat-multiset — 判定: 支持

**特性**：flat_multiset（container/flat_multiset）｜ **paper**：P1222R4｜ cppreference: `cppreference en/cpp/container/flat_multiset.html; draft [flat.multiset]`。
**为什么引入**：sorted contiguous adaptor allowing duplicate keys (multiset counterpart of flat_set)。
**用例（穿透性）**：flat_multiset{3,1,2,1,1} + insert(2): size 6, count(1)=3 count(2)=2, equal_range(2) span 2, front=1 back=3, is_sorted=1。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3b793e65f45b019e45bd91668080581a |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 3b793e65f45b019e45bd91668080581a |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 3b793e65f45b019e45bd91668080581a |

**备注**：__cpp_lib_flat_set undefined in ftlc (known #701).
**判定：支持**
