# 05-ranges-rbegin — ranges::rbegin

**判定：支持**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/rbegin.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.access.rbegin]。
- **为什么引入**：reverse-iteration CPO over member rbegin / ADL rbegin / bidirectional make_reverse_iterator.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 05-ranges-rbegin — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=b73d2373d5c523c47eded752ce79b1e9 out=40 43210 321 1 4|
   clang run_rc=0 md5=b73d2373d5c523c47eded752ce79b1e9 out=40 43210 321 1 4|
   ftlc run_rc=0 md5=b73d2373d5c523c47eded752ce79b1e9 out=40 43210 321 1 4|
-- n01neg : gcc_cc=1 clang_cc=1 ftlc_cc=1
   gcc run=not_run cc=1 err_first=05-ranges-rbegin//n01neg.cpp:7:32: error: no match for call to '(const std::ranges::__access::_RBegin) (std::forward_list<i
   clang run=not_run cc=1 err_first=05-ranges-rbegin//n01neg.cpp:7:13: error: no matching function for call to object of type 'const ranges::__access::_RBegin'
   ftlc run=not_run cc=1 err_first=05-ranges-rbegin//n01neg.cpp:7:13: error: no matching function for call to '__ranges_rbegin(std::forward_list<int>)'
- **判定依据**：case three-way cc=0 run=0 same md5; n01neg forward_list (no bidirectional) three-way cc=1
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
