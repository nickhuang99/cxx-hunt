# 08-local_t — std::chrono::local_t / local_time / local_days (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::local_t / local_time / local_days · **paper**：P1466R3? · **page**：chrono/local_t
- **规范**：cppreference `cpp/chrono/local_t.html` + ISO `time.local.*`
- **为什么引入**：引入动机：表示「本地时间、时区未定的」伪时钟（仅作 time_point 的 clock 参数）。
- **用例**：`case.cpp` — 三方一致：!is_clock_v<local_t>、local_seconds/local_days 别名、floor<days>、流输出 "2024-03-15"、加 days 与差值。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：33c844b8cc9323bdee5d675408421e6a; 33c844b8cc9323bdee5d675408421e6a; 33c844b8cc9323bdee5d675408421e6a
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
