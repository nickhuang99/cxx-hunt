# views-as-const — 判定: 支持

**特性**：P2278R4 | views::as_const (+ const_range, constant_range)。**paper**：P2278R4。
**为什么引入 / 规范**：read: cppreference cpp/ranges/as_const_view; why: view of a range as const, avoiding accidental mutation. 3-way cc=0 md5 11359c7557baf596e0a7703423b5ea78; static_assert(ranges::constant_range<...>) OK; __cpp_lib_ranges_as_const=202311L same 3.

**case.cpp**：views-as-const/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 11359c7557baf596e0a7703423b5ea78 |
| clang 23.1.7 | 0 | 0 | 11359c7557baf596e0a7703423b5ea78 |
| ftlc 0.5.5 | 0 | 0 | 11359c7557baf596e0a7703423b5ea78 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
