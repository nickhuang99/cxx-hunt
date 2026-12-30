# p2136r3-invoke-r — std::invoke_r() (FTM)*

**判定：支持**

- **规范**：P2136R3（std::invoke_r() (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供带显式返回类型的 std::invoke_r<R>(f,args...)，让 std::invoke 在需要时完成转换（invoke<R> 的替代），适用于 expected/函数式转接等。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：invoke_r<int>(fn,args) / invoke_r<short>(lambda) / member call md5 6c3a78a4 same all 3
- **FTM**：__cpp_lib_invoke_r

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
