# flat-multimap-erase-if — 判定: 支持

**特性**：erase_if(std::flat_multimap)（container/flat_multimap/erase_if）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_multimap/erase_if.html; draft [flat.multimap.erasure] (flat.multimap.erasure.html)`。
**为什么引入**：non-member erase_if for flat containers: erase all elements satisfying predicate, returns count。
**用例（穿透性）**：flat_multimap{{1,10},{1,11},{2,20},{3,30},{4,40}}; erase_if(pred keys even) -> erased=2 size=3, order 1:10 1:11 3:30; erase_if(false) -> erased_none=0。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3814fdfdf58643129f726c566d63cfaa |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 3814fdfdf58643129f726c566d63cfaa |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 3814fdfdf58643129f726c566d63cfaa |

**备注**：
**判定：支持**
