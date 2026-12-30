# p0943r6-stdatomic-h — <stdatomic.h> (FTM)*

**判定：支持**

- **规范**：P0943R6（<stdatomic.h> (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：让 C++ 与 C 共用 <stdatomic.h>（C 兼容头，提供 atomic_int 等类型与 atomic_* 自由函数），统一 C/C++ 的原子接口。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：<stdatomic.h> atomic_int/atomic_init/atomic_fetch_add/ATOMIC_INT_LOCK_FREE same all 3 (md5 8c0e5d7a...)
- **FTM**：C++ <stdatomic.h>

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
