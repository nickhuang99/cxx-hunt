# 01-clock_time_conversion — std::chrono::clock_time_conversion (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::clock_time_conversion · **paper**：P1466R3? (C++20 chrono conversions; no local P paper) · **page**：chrono/clock_time_conversion
- **规范**：cppreference `cpp/chrono/clock_time_conversion.html` + ISO `/mnt/sda3/diabloforum/cxx-2026-12-02/time.clock.cast.id.html`, `time.clock.cast.sys.html`, `time.clock.cast.html`
- **为什么引入**：引入动机：让 clock_cast 有了可特化/可检测的转换 trait，用户自定义 clock 也能接线。
- **用例**：`case.cpp` — 三方一致：utc<->system 转换、identity specialization、generic to_sys/from_sys 与 to_utc/from_utc 路径、is_empty 检查；system_clock<->tai_clock 无直接转换（tai 只有 to_utc/from_utc）→ conv<system_clock,tai_clock>=0 一致。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：5fa2c303be1e8dcbb6c59f51943a20b3; 5fa2c303be1e8dcbb6c59f51943a20b3; 5fa2c303be1e8dcbb6c59f51943a20b3
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
