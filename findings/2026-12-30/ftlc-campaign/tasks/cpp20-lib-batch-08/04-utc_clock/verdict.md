# 04-utc_clock — std::chrono::utc_clock (+utc_time/utc_seconds/get_leap_second_info/leap_second_info) (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::utc_clock (+utc_time/utc_seconds/get_leap_second_info/leap_second_info) · **paper**：P1466R3? (C++20) · **page**：chrono/utc_clock
- **规范**：cppreference `cpp/chrono/utc_clock.html` + ISO `time.clock.utc.*` / `time.cal.leap.*`
- **为什么引入**：引入动机：UTC 时钟把闰秒计入时间尺度（utc_clock epoch 1970-01-01 与 system_clock 对齐，官方 UTC epoch 1972 为兼容而不用）。
- **用例**：`case.cpp` — 三方一致：27 个闰秒 epoch 前后 ±2 秒的 from_sys/to_sys/get_leap_second_info 全表 274 行输出逐字节相同（含 is_leap_second 与 elapsed 计数、1972 前 elapsed=0）。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：3c6e1ee089d2aba4ec1d917ee768de0b; 3c6e1ee089d2aba4ec1d917ee768de0b; 3c6e1ee089d2aba4ec1d917ee768de0b
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
