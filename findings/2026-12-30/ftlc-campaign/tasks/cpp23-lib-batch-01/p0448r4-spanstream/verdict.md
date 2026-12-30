# p0448r4-spanstream — <spanstream>: string-stream with std::span-based buffer (FTM)*

**判定：支持**

- **规范**：P0448R4（<spanstream>: string-stream with std::span-based buffer (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供基于 std::span 缓冲区的 spanstream / ispanstream / ospanstream，免去分配且可绑定固定缓冲区做流式解析/格式化。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：ispanstream/ospanstream/spanstream read+write same all 3 (md5 3cebf1ab...)
- **FTM**：__cpp_lib_spanstream

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
