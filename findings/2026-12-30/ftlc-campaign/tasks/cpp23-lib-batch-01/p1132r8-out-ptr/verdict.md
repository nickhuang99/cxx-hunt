# p1132r8-out-ptr — std::out_ptr(), std::inout_ptr() (FTM)*

**判定：支持**

- **规范**：P1132R8（std::out_ptr(), std::inout_ptr() (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供 std::out_ptr / std::inout_ptr，桥接智能指针与 C API 的 T** 出参（含 shared_ptr + deleter、unique_ptr、裸指针），并支持释放器回调。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：out_ptr(unique_ptr) / inout_ptr(unique_ptr) / out_ptr(shared_ptr, deleter) / out_ptr(int*) all work: output '42 7 42 1 42' md5 8dadddfb same all 3; note: shared_ptr without explicit deleter is rejected by libstdc++ per P1132R8
- **FTM**：__cpp_lib_out_ptr

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
