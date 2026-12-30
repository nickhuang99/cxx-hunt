# flat-multimap-swap — 判定: 支持

**特性**：std::swap(std::flat_multimap)（container/flat_multimap/swap2）｜ **paper**：P0429R9｜ cppreference: `cppreference en/cpp/container/flat_multimap/swap2.html`。
**为什么引入**：member swap + std::swap specialization for flat_multimap (O(1) container swap)。
**用例（穿透性）**：a.swap(b) then std::swap(a,b) on flat_multimap{{1,1},{2,2}} vs {{9,9}}; checks sizes and begin()->first after each swap。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d63afcf7fb08b5f863ffe1d4b1bc4d62 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | d63afcf7fb08b5f863ffe1d4b1bc4d62 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | d63afcf7fb08b5f863ffe1d4b1bc4d62 |

**备注**：known #822 (flat swap unconditional noexcept) not re-tested here.
**判定：支持**
