# views-cartesian-product — 判定: 支持

**特性**：P2374R4 P2540R1 | views::cartesian_product。**paper**：P2374R4/ P2540R1。
**为什么引入 / 规范**：read: cppreference cpp/ranges/cartesian_product_view; why: Cartesian product of ranges as a view (multi-dimensional iteration). 3-way cc=0 md5 252eeae64260fecbf6d9a4116b1eab18; empty-range product distance==0 same 3; __cpp_lib_ranges_cartesian_product 202207L.

**case.cpp**：views-cartesian-product/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 252eeae64260fecbf6d9a4116b1eab18 |
| clang 23.1.7 | 0 | 0 | 252eeae64260fecbf6d9a4116b1eab18 |
| ftlc 0.5.5 | 0 | 0 | 252eeae64260fecbf6d9a4116b1eab18 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
