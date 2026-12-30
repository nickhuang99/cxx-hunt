# layout-right — 判定: 支持

**特性**：layout_right（container/mdspan/layout_right）｜ **paper**：P0009R18｜ cppreference: `cppreference en/cpp/container/mdspan/layout_right.html`。
**为什么引入**：row-major layout mapping policy (default for mdspan)。
**用例（穿透性）**：mapping<extents<int,2,3>>: (1,2)->5, (1,0)->3, stride(0)=3 stride(1)=1, required_span_size=6; mdspan<int,E>::layout_type is layout_right; span(1,2)==5。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 410c37f013d9821e14b982fb058d7502 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 410c37f013d9821e14b982fb058d7502 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 410c37f013d9821e14b982fb058d7502 |

**备注**：
**判定：支持**
