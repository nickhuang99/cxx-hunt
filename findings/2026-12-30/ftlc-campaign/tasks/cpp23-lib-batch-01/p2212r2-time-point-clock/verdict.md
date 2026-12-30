# p2212r2-time-point-clock — Relaxing requirements for time_point<>::clock

**判定：支持**

- **规范**：P2212R2（Relaxing requirements for time_point<>::clock）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：放宽 time_point 对 clock 的要求：time_point<Clock,Duration> 不再要求 Duration 与 Clock::duration 相同（此前标准强制的约束无实践必要）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：time_point<MyClock, seconds> (duration != Clock::duration) accepted md5 999aa596 same all 3
- **FTM**：(no macro)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
