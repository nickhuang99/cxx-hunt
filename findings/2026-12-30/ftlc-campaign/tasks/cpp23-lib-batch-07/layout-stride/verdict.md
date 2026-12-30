# layout-stride — 判定: 支持

**特性**：layout_stride（container/mdspan/layout_stride）｜ **paper**：P2604R0｜ cppreference: `cppreference en/cpp/container/mdspan/layout_stride.html; draft [mdspan.layout.stride]`。
**为什么引入**：general strided layout mapping policy (arbitrary strides, e.g. subviews)。
**用例（穿透性）**：mapping with strides {1,2} over 2x3: (1,2)->5, stride=1,2, required_span_size=6, is_exhaustive=0 (non-exhaustive stride), is_strided=1; mdspan<int,E,layout_stride> span(1,1)=4 (index 1*1+1*2=3 -> data[3]=4)。

**三方实测**（`-std=c++23 -O0`；完整输出见 result.txt，命令见 cmd.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f7def41002fbb2c0d69e3ac36d0c85d2 |
| clang 23.1.7 (gcc16 headers) | 0 | 0 | f7def41002fbb2c0d69e3ac36d0c85d2 |
| ftlc 0.5.5 (FTLC_NOCACHE=1) | 0 | 0 | f7def41002fbb2c0d69e3ac36d0c85d2 |

**备注**：known #808/#809/#850 (layout_stride is_exhaustive / default-ctor stride bugs) not re-checked here; positive case agrees.
**判定：支持**
