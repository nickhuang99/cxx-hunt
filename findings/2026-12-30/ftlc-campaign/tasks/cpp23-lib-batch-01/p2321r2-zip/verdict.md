# p2321r2-zip — zip: views::zip, views::zip_transform, views::adjacent, and views::adjacent_transform (FTM)*

**判定：支持**

- **规范**：P2321R2（zip: views::zip, views::zip_transform, views::adjacent, and views::adjacent_transform (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供 views::zip / zip_transform / adjacent / adjacent_transform（及 pair/tuple 的 tuple 协议），让多范围同步遍历/相邻元素处理不用手写索引。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：zip/zip_transform/adjacent<2>/adjacent_transform<2> md5 19c9ef53 same all 3; zip length = shortest (1); adjacent<2> on empty range = 0 (neg_different_length_adj.cpp)
- **FTM**：(no __cpp_lib macro in libstdc++ 16 / ftlc)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
