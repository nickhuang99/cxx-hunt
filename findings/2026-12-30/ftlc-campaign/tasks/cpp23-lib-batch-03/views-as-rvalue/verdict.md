# views-as-rvalue — 判定: 支持

**特性**：P2446R2 | views::as_rvalue。**paper**：P2446R2。
**为什么引入 / 规范**：read: cppreference cpp/ranges/as_rvalue_view; why: adapt lvalue ranges for move iteration. 3-way cc=0 md5 79be963baadd7ce1bffee9e16558d52d; *it is rvalue ref; __cpp_lib_ranges_as_rvalue 202207L same 3.

**case.cpp**：views-as-rvalue/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 79be963baadd7ce1bffee9e16558d52d |
| clang 23.1.7 | 0 | 0 | 79be963baadd7ce1bffee9e16558d52d |
| ftlc 0.5.5 | 0 | 0 | 79be963baadd7ce1bffee9e16558d52d |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
