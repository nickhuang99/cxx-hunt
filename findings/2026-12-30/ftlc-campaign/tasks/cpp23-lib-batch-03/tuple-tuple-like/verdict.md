# tuple-tuple-like — 判定: 支持

**特性**：P2165R4 | tuple/tuple-like (pair) construction, comparison, assignment。**paper**：P2165R4。
**为什么引入 / 规范**：read: cppreference cpp/utility/tuple/tuple + cpp/utility/tuple/operator_cmp; why: unify tuple and tuple-like (pair/array/subrange) construction/comparison/assignment. 3-way cc=0 md5 322741812b2aa586d5a9ba99324aeb76; tuple==pair, tuple<pair>, tuple assignment from pair OK; tuple<3>(pair,3) rejected by all 3; __cpp_lib_tuple_like 202207L same 3 (cppref says 202311L, libstdc++16 202207L).

**case.cpp**：tuple-tuple-like/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 322741812b2aa586d5a9ba99324aeb76 |
| clang 23.1.7 | 0 | 0 | 322741812b2aa586d5a9ba99324aeb76 |
| ftlc 0.5.5 | 0 | 0 | 322741812b2aa586d5a9ba99324aeb76 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
