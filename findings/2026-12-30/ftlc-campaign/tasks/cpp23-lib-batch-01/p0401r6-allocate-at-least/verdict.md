# p0401r6-allocate-at-least — Providing size feedback in the Allocator interface (FTM)*

**判定：支持**

- **规范**：P0401R6（Providing size feedback in the Allocator interface (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给 Allocator 增加 allocate_at_least(n)，让分配器可返回实际可用容量（如 malloc 的整块大小），减少容器扩容与内存浪费；配 std::allocation_result。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：allocate_at_least returns allocation_result<T*> with count>=10; allocator_traits::allocate_at_least same all 3 (md5 6826b7d7...)
- **FTM**：__cpp_lib_allocate_at_least

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
