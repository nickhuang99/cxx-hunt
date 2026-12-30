# 17-year_month_day — std::chrono::year_month_day (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::year_month_day · **paper**：P1466R3? · **page**：chrono/year_month_day
- **规范**：cppreference `cpp/chrono/year_month_day.html` + ISO `time.cal.ymd.*`
- **为什么引入**：引入动机：完整的日历日期类型（年/月/日），与 sys_days 可互转。
- **用例**：`case.cpp` — 三方一致：sys_days→ymd 扫 234 点；yy×month×day ok 全表；±months 含 31 日 clamp、±years、可逆性；ymd 排序（含负年/负数比较 3 点）；ok 的月/日越界表。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：26e0ee8f8768c53865e9f94a4241add2; 26e0ee8f8768c53865e9f94a4241add2; 26e0ee8f8768c53865e9f94a4241add2
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
