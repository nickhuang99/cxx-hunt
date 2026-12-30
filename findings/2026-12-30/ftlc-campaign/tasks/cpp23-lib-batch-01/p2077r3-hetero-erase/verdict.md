# p2077r3-hetero-erase — Heterogeneous erasure overloads for associative containers (FTM)*

**判定：支持**

- **规范**：P2077R3（Heterogeneous erasure overloads for associative containers (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给关联容器（map/set/unordered）增加异构 erase 重载（按 key_view/透明比较器直接按 string_view 等删除），配合 C++14 透明查找，避免临时构造 key。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：map/set with transparent Cmp: erase(string_view) returns 1, size 2/2 md5 ac314bf4 same all 3
- **FTM**：__cpp_lib_associative_heterogeneous_erasure

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
