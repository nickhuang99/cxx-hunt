# ranges-iterators-nonranges-algos — 判定: 支持

**特性**：P2408R5 | counted_iterator/range-for iterator into std::sort/copy/find。**paper**：P2408R5。
**为什么引入 / 规范**：read: cppreference cpp/iterator/counted_iterator + cpp/algorithm; why: C++20 range iterators have no iterator_category; fix std:: algorithms for C++20 iterator concepts. 3-way cc=0 md5 da319359bf8300b3a049e5e12f6eedb2: std::sort on counted_iterator view, std::find, std::copy to back_inserter all OK.

**case.cpp**：ranges-iterators-nonranges-algos/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | da319359bf8300b3a049e5e12f6eedb2 |
| clang 23.1.7 | 0 | 0 | da319359bf8300b3a049e5e12f6eedb2 |
| ftlc 0.5.5 | 0 | 0 | da319359bf8300b3a049e5e12f6eedb2 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
