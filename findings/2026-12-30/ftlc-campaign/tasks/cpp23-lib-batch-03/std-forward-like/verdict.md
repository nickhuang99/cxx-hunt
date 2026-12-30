# std-forward-like — 判定: 支持

**特性**：P2445R1 | std::forward_like。**paper**：P2445R1。
**为什么引入 / 规范**：read: cppreference cpp/utility/forward_like; why: forward a member/subobject preserving value category+const of the enclosing object. static_assert lvalue/rvalue/const propagation + runtime: 3-way cc=0 md5 03ab87f535ce3eeca2abc48ffd816ae4; __cpp_lib_forward_like 202207L same 3.

**case.cpp**：std-forward-like/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 03ab87f535ce3eeca2abc48ffd816ae4 |
| clang 23.1.7 | 0 | 0 | 03ab87f535ce3eeca2abc48ffd816ae4 |
| ftlc 0.5.5 | 0 | 0 | 03ab87f535ce3eeca2abc48ffd816ae4 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
