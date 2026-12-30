# 20-year_month_weekday_last — std::chrono::year_month_weekday_last (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::year_month_weekday_last · **paper**：P1466R3? · **page**：chrono/year_month_weekday_last
- **规范**：cppreference `cpp/chrono/year_month_weekday_last.html` + ISO `time.cal.ymwdlast.*`
- **为什么引入**：引入动机：某年某月的最后一个星期几。
- **用例**：`case.cpp` — 三方一致：2023/2024 × 12 月 × 7 星期的 ok()/sys_days 全表、±months/±years、weekday_last().ok()、相等比较。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：9ac788135dba0f95564ab4c830fdf6d1; 9ac788135dba0f95564ab4c830fdf6d1; 9ac788135dba0f95564ab4c830fdf6d1
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
