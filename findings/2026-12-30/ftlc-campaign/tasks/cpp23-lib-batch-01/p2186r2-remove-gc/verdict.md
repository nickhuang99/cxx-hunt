# p2186r2-remove-gc — Remove Garbage Collection and Reachability-Based Leak Detection (library support)

**判定：支持**

- **规范**：P2186R2（Remove Garbage Collection and Reachability-Based Leak Detection (library support)）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：移除已被废弃的 GC/指针可达性支持接口（get_pointer_safety、declare_reachable、__STDCPP_GC_SUPPORT 等），清理标准库遗留无用设施。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：P2186R2 removed names are NOT declared: 5 direct-name probes (get_pointer_safety, declare_reachable, undeclare_reachable, declare_no_pointers, pointer_safety) all compile rc=1 in all 3 compilers; positive case runs 'gc_removed_ok=1 gc_macro=0' md5 b6084af8 same all 3; __STDCPP_GC_SUPPORT undefined all 3
- **FTM**：(removes __STDCPP_GC_SUPPORT)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
