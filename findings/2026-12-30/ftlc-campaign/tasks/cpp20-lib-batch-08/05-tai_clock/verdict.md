# 05-tai_clock — std::chrono::tai_clock (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::tai_clock · **paper**：P1466R3? (C++20) · **page**：chrono/tai_clock
- **规范**：cppreference `cpp/chrono/tai_clock.html` + ISO `time.clock.tai.*`
- **为什么引入**：引入动机：国际原子时（无闰秒）作为与 utc 并列的 Clock。
- **用例**：`case.cpp` — 三方一致：from_utc/to_utc 往返（off=378691210 秒差）、1972 与 2024 的 TAI-UTC 偏移差、tai1970 均为 0（epoch 定义：1958-01-01 TAI = 1957-12-31 23:59:50 UTC，与 utc_clock 1970 epoch 差固定偏移）。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：20e153b7cc1f6628ee9dd0a2923f60e2; 20e153b7cc1f6628ee9dd0a2923f60e2; 20e153b7cc1f6628ee9dd0a2923f60e2
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
