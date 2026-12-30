# 13-ranges-cdata — ranges::cdata

**判定：DIFF**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/cdata.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.prim.cdata]。
- **为什么引入**：const pointer-to-first-element CPO (const_cast the range, then ranges::data).
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 13-ranges-cdata — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=b5aa3904861f1929fe6b70c896182fdf out=1 9 1|
   clang run_rc=0 md5=b5aa3904861f1929fe6b70c896182fdf out=1 9 1|
   ftlc run_rc=0 md5=b5aa3904861f1929fe6b70c896182fdf out=1 9 1|
-- repro_min : gcc_cc=1 clang_cc=1 ftlc_cc=0
   gcc run=not_run cc=1 err_first=13-ranges-cdata//repro_min.cpp:9:31: error: no match for call to '(const std::ranges::__access::_CData) (MutOnly&)'
   clang run=not_run cc=1 err_first=13-ranges-cdata//repro_min.cpp:9:13: error: no matching function for call to object of type 'const ranges::__access::_CData
   ftlc run_rc=0 md5=d41d8cd98f00b204e9800998ecf8427e out=
- **判定依据**：case three-way cc=0 run=0 same md5; repro_min: cdata on non-const-only range -> gcc/clang cc=1, ftlc cc=0 (same __ftl_pconst relaxation as 03/04/07)
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
