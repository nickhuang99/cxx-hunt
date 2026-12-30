# p1642r11-freestanding — 判定: ftlc-unsupported

**特性**：P1642R11 | freestanding library easy <utility>/<ranges>/<iterator>。**paper**：P1642R11。
**为什么引入 / 规范**：read: cppreference cpp/freestanding + cpp/header/utility; why: make utility/ranges/iterator usable without hosted stdlib in freestanding. Hosted case.cpp 3-way cc=0 run md5 82926d50ce936f5bda530ddcbffbd242. DIFF-probe: -ffreestanding is REJECTED by ftlc: `ftlc: error: '-ffreestanding': not an option FTLC knows` (rc=2, -fno-freestanding too); gcc -ffreestanding cc=0, clang -ffreestanding -c cc=0. Also gcc -ffreestanding rejects hosted <vector> while ftlc has no freestanding mode (-nostdlib -> "FTLC does not support it: every program gets FTLC's own C and C++ runtime"); __cpp_lib_freestanding_* = 0 macros in ftlc (gcc/clang define 7, none for utility/ranges/iterator, so those 3 macros simply not in libstdc++16 yet). gaps: 不支持 freestanding 模式。

**case.cpp**：p1642r11-freestanding/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 82926d50ce936f5bda530ddcbffbd242 |
| clang 23.1.7 | 0 | 0 | 82926d50ce936f5bda530ddcbffbd242 |
| ftlc 0.5.5 | 0 | 0 | 82926d50ce936f5bda530ddcbffbd242 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：ftlc-unsupported**
