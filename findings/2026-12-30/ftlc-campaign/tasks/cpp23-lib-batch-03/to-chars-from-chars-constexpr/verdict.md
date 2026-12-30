# to-chars-from-chars-constexpr — 判定: 支持

**特性**：P2291R3 | constexpr to_chars/from_chars integral。**paper**：P2291R3。
**为什么引入 / 规范**：read: cppreference cpp/utility/to_chars/from_chars; why: allow integral conversions in constant evaluation. static_assert does to_chars/from_chars (dec+hex) at compile time: 3-way cc=0 md5 d2851c97236ceff8e4ad88ce3020bdda; __cpp_lib_to_chars=201611L same 3.

**case.cpp**：to-chars-from-chars-constexpr/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d2851c97236ceff8e4ad88ce3020bdda |
| clang 23.1.7 | 0 | 0 | d2851c97236ceff8e4ad88ce3020bdda |
| ftlc 0.5.5 | 0 | 0 | d2851c97236ceff8e4ad88ce3020bdda |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
