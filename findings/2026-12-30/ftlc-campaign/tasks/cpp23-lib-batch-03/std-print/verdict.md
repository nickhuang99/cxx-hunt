# std-print — 判定: 支持

**特性**：P2093R14 P2539R4 | std::print/std::println/std::print(stderr,...)。**paper**：P2093R14/ P2539R4。
**为什么引入 / 规范**：read: cppreference cpp/utility/print; why: unformatted/unbuffered Unicode-aware formatted output without iostream. 3-way cc=0 md5 215d2f7510fb23f5ac37c3a3196b6ce9 for print/println/println(plain); std::print(stderr,..)/println(stdout,..) same 3-way (err 1 / out 2). Note __cpp_lib_print ftlc=202207L vs 202406L gcc/clang, __cpp_lib_format 201907L vs 202304L (known #701).

**case.cpp**：std-print/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 215d2f7510fb23f5ac37c3a3196b6ce9 |
| clang 23.1.7 | 0 | 0 | 215d2f7510fb23f5ac37c3a3196b6ce9 |
| ftlc 0.5.5 | 0 | 0 | 215d2f7510fb23f5ac37c3a3196b6ce9 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
