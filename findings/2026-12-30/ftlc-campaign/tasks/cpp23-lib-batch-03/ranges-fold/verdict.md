# ranges-fold — 判定: 支持

**特性**：P2322R6 | fold_left/fold_right/fold_left_first/fold_left_with_iter/...。**paper**：P2322R6。
**为什么引入 / 规范**：read: cppreference cpp/algorithm/ranges/fold_left; why: range-based left/right folds. 3-way cc=0 md5 f54691770c260ecc3af412ebf1dfc02c; empty fold_left_first/right_last -> nullopt all 3; __cpp_lib_ranges_fold 202207L same 3.

**case.cpp**：ranges-fold/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | f54691770c260ecc3af412ebf1dfc02c |
| clang 23.1.7 | 0 | 0 | f54691770c260ecc3af412ebf1dfc02c |
| ftlc 0.5.5 | 0 | 0 | f54691770c260ecc3af412ebf1dfc02c |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
