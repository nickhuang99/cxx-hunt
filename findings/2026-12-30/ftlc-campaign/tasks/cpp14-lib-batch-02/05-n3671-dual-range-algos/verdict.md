# 05-n3671-dual-range-algos — 支持

**feature**：Dual-Range std::equal, std::is_permutation, std::mismatch · **paper**：N3671
- **规范/为什么引入**：N3671 为 `equal`/`is_permutation`/`mismatch` 增加 (first1,last1,first2,last2) 两范围重载（避免调用方自行保证长度相等），C++14 起可用。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/equal.html`、`mismatch.html`。
- **用例**：`case.cpp`：vector 与 list 异容器 equal、不等 equal、长度不同（短/长两方向）、is_permutation（同序/乱序/不等/长度不同）、mismatch 定位、谓词版 equal/mismatch/is_permutation。
- **三方实测**：gcc/clang/ftlc 全 cc=0, run=0，md5 `17c57d86d88a53feb3429d76c5307007`（`e=1000 p=1100 m1=2:3,9 m2=3 ep=1 mp=0 pp=0`）一致 → **支持**；`q6`（长度不等：is_permutation→false、equal→false、mismatch 停在短端）三方 `d1=0 d2=0 mm=3:ne` 一致。
- **已知 #701**：FTM `__cpp_lib_robust_nonmodifying_seq_ops` 在 ftlc 未定义（gcc/clang=201304L）——已在 issue **#701** 的 43 个未定义宏清单里（已核实 issue 正文），不重复报；功能本身实测可用。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
