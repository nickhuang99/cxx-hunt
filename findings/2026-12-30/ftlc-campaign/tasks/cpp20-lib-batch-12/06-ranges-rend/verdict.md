# 06-ranges-rend — ranges::rend

**判定：DIFF**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/rend.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.access.rend]。
- **为什么引入**：reverse sentinel CPO companion of ranges::rbegin.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 06-ranges-rend — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=1
   gcc run_rc=0 md5=383a53881e883ff0ff2792a0f7bd1774 out=0 1 1 1|
   clang run_rc=0 md5=383a53881e883ff0ff2792a0f7bd1774 out=0 1 1 1|
   ftlc run=not_run cc=1 err_first=06-ranges-rend//case.cpp:11:13: error: no matching function for call to '__ranges_rbegin(int[3])'
-- repro_min : gcc_cc=0 clang_cc=0 ftlc_cc=1
   gcc run_rc=0 md5=d41d8cd98f00b204e9800998ecf8427e out=
   clang run_rc=0 md5=d41d8cd98f00b204e9800998ecf8427e out=
   ftlc run=not_run cc=1 err_first=06-ranges-rend//repro_min.cpp:7:9: error: no matching function for call to '__ranges_rbegin(int[3])'
- **判定依据**：case/repro_min: ranges::rend(array) evaluated BEFORE ranges::rbegin in same TU -> ftlc cc=1 'no matching function for call to __ranges_rbegin(int[3])'; gcc/clang cc=0 run=0. Swap order -> ftlc OK => order-dependent resolution bug
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
