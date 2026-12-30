# p0881r7-stacktrace — Stacktrace library (FTM)*

**判定：DIFF**

- **规范**：P0881R7+P2301R1（Stacktrace library (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：补齐标准库缺失的栈回溯接口（P0881R7 的 stacktrace + P2301R1 的 std::stacktrace 别名/stream 支持），让程序能拿到当前调用栈而无需依赖平台 API。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=false；详见 result.txt 与 cmd.txt
- **依据/备注**：DIFF: ftlc <stacktrace> is a stub — all 3 compile (cc=0) but gcc/clang print nonempty=1 has_inner=1 total_ge1=1 (md5 c222fa4fd35ad597e2ef35ae4e37f3bd), ftlc prints nonempty=0 has_inner=0 total_ge1=0 (md5 cab002f253fefd0dfa0f4ee6c33fc01c); current() returns empty(), size()==0, operator[] __builtin_trap() (locale.hpp:1031-1043); repro_min.cpp 1/1/0 -> issue-draft.md
- **FTM**：__cpp_lib_stacktrace

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
