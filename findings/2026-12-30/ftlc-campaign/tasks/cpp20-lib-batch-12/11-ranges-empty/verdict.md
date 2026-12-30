# 11-ranges-empty — ranges::empty

**判定：支持**

- **规范**：P0896R4（ranges CPO 系列，C++20）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/empty.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/` 条款 [range.prim.empty]。
- **为什么引入**：emptiness CPO: member empty(), size()==0, or begin==end.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例），反例 `n01neg.cpp` / 最小复现 `repro_min.cpp`（如有）；完整矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7）：
# 11-ranges-empty — three-way -std=c++20 -O0 ; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers)
# env: ftlc 0.5.5 (x64-linux)  / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc178 / Linux 5.15.0-185-generic
# cmd: see cmd.txt
-- case : gcc_cc=0 clang_cc=0 ftlc_cc=0
   gcc run_rc=0 md5=6247661a5d67e685fdc60fda81d590e4 out=0 0 1 0 1 1 0 1 0|
   clang run_rc=0 md5=6247661a5d67e685fdc60fda81d590e4 out=0 0 1 0 1 1 0 1 0|
   ftlc run_rc=0 md5=6247661a5d67e685fdc60fda81d590e4 out=0 0 1 0 1 1 0 1 0|
- **判定依据**：case three-way cc=0 run=0 same md5 (member empty / size==0 / begin==end paths)
- **FTM**：ftlc `__cpp_lib_ranges=201911L` vs gcc/clang `202110L`（`__cpp_lib_string_view` 201606L vs 201803L）— 属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux) FTLC_NOCACHE=1 / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers) ; -std=c++20 -O0 ; sandbox /tmp/ftlc-b12-OWiHs7
