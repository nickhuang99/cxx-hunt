# layout-left — 判定: 支持

**特性**：layout_left（container/mdspan/layout_left）｜ **paper**：P0009R18｜ cppreference: `cppreference en/cpp/container/mdspan/layout_left.html; draft [mdspan.layout.left]`。
**为什么引入**：column-major layout mapping policy for mdspan。
**用例（穿透性）**：mapping<extents<int,2,3>>: (1,2)->5, (0,1)->2, stride(0)=1 stride(1)=2, required_span_size=6, unique/exhaustive/strided; mdspan<int,E,layout_left> span(1,2)==5。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 305d919ebecbc14bed3b7ade4bf1afef |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | 305d919ebecbc14bed3b7ade4bf1afef |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | 305d919ebecbc14bed3b7ade4bf1afef |

**备注**：
**判定：支持**
