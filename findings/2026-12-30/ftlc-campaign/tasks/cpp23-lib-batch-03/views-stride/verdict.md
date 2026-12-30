# views-stride — 判定: 支持

**特性**：P1899R3 | views::stride。**paper**：P1899R3。
**为什么引入 / 规范**：read: cppreference cpp/ranges/stride_view; why: take every Nth element as a view. 3-way cc=0 md5 4e608c8ae7395eb682e3bf822c84a4e6; __cpp_lib_ranges_stride=202207L same 3. Edge stride(0) precondition >0 violated: gcc/clang assert-abort SIGABRT(134), ftlc SIGFPE(136) — all UB/precondition violation, not DIFF.

**case.cpp**：views-stride/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4e608c8ae7395eb682e3bf822c84a4e6 |
| clang 23.1.7 | 0 | 0 | 4e608c8ae7395eb682e3bf822c84a4e6 |
| ftlc 0.5.5 | 0 | 0 | 4e608c8ae7395eb682e3bf822c84a4e6 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
