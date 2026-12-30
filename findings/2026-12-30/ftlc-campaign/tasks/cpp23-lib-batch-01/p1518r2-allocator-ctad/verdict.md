# p1518r2-allocator-ctad — Non-deduction context for allocators in container deduction guides

**判定：支持**

- **规范**：P1518R2（Non-deduction context for allocators in container deduction guides）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：容器类模板推导指引不应用分配器作推导参数（P1518R2），避免 CTAD 把 allocator 影响元素类型推导产生意外结果。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：vector<T>/basic_string CTAD ignores allocator (deduces vector<int,MyAlloc<int>>): md5 0b65cc58 same all 3
- **FTM**：(no macro)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
