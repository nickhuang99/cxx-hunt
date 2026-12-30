# 03-ranges-cbegin — ranges::cbegin

**判定：DIFF**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cbegin.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.access.cbegin]。
- **为什么引入**：obtains a const_iterator without requiring the caller to spell the const_cast to a const range.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 03-ranges-cbegin — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=189c5624b1f1059b074fe7869cc6fbc7 out=1 4 4 111 3|
   clang run_rc=0 md5=189c5624b1f1059b074fe7869cc6fbc7 out=1 4 4 111 3|
   ftlc run_rc=0 md5=189c5624b1f1059b074fe7869cc6fbc7 out=1 4 4 111 3|
-- n01neg : gcc_cc=1 clang_cc=1 ftlc_cc=0
   gcc run=not_run cc=1 err_first=03-ranges-cbegin//n01neg.cpp:11:32: error: no match for call to '(const std::ranges::__access::_CBegin) (MutOnly&)'
   clang run=not_run cc=1 err_first=03-ranges-cbegin//n01neg.cpp:11:13: error: no matching function for call to object of type 'const ranges::__access::_CBegin
   ftlc run_rc=0 md5=d41d8cd98f00b204e9800998ecf8427e out=
-- repro_min : gcc_cc=1 clang_cc=1 ftlc_cc=0
   gcc run=not_run cc=1 err_first=03-ranges-cbegin//repro_min.cpp:9:32: error: no match for call to '(const std::ranges::__access::_CBegin) (MutOnly&)'
   clang run=not_run cc=1 err_first=03-ranges-cbegin//repro_min.cpp:9:13: error: no matching function for call to object of type 'const ranges::__access::_CBeg
   ftlc run_rc=0 md5=d41d8cd98f00b204e9800998ecf8427e out=
- **判定依据**：case three-way cc=0 run=0 same md5; repro_min/n01neg: MutOnly (non-const begin) -> gcc/clang cc=1, ftlc cc=0 (cbegin ignores const-cast requirement; __ftl_pconst falls back to non-const range)
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
