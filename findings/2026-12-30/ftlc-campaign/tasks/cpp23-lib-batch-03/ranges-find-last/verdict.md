# ranges-find-last — 判定: 支持

**特性**：P1223R5 | ranges::find_last/_if/_if_not returning subrange。**paper**：P1223R5。
**为什么引入 / 规范**：read: cppreference cpp/algorithm/ranges/find_last; why: find last match (symmetric with find_first). 3-way cc=0 run md5 8e3cfd8c3ce47087674e4dc39138490a; empty result .empty()==1; __cpp_lib_ranges_find_last=202207L same 3.

**case.cpp**：ranges-find-last/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 8e3cfd8c3ce47087674e4dc39138490a |
| clang 23.1.7 | 0 | 0 | 8e3cfd8c3ce47087674e4dc39138490a |
| ftlc 0.5.5 | 0 | 0 | 8e3cfd8c3ce47087674e4dc39138490a |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
