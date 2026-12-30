# ranges-contains — 判定: 支持

**特性**：P2302R4 | ranges::contains/contains_subrange。**paper**：P2302R4。
**为什么引入 / 规范**：read: cppreference cpp/algorithm/ranges/contains; why: membership test for ranges (no more find != end). 3-way cc=0 md5 71f295b2750febbc5ec69c3cecd9ccd4; empty-range contains_subrange(empty) == 1 same 3; __cpp_lib_ranges_contains 202207L same 3.

**case.cpp**：ranges-contains/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 71f295b2750febbc5ec69c3cecd9ccd4 |
| clang 23.1.7 | 0 | 0 | 71f295b2750febbc5ec69c3cecd9ccd4 |
| ftlc 0.5.5 | 0 | 0 | 71f295b2750febbc5ec69c3cecd9ccd4 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
