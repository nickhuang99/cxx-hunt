# 07-year_month — year_month — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::year_month`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.year.month] / [time.cal.year.month.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示不指定日的年月组合，是月份/年份算术（months/years）与 year_month_day 等组合的中心类型。
- **用例**（`case.cpp`）：constexpr 2024y/June；ym+months{7}->2025-1（回绕进位）、-years{3}->2022-1、-months{13}->2023-5；diff=14；year_month 排序与 ==；month 0 !ok；流输出含 invalid month 文本。
- **实测**：case 三方 cc=0 run=0 md5 0057b9fbede06cace24d372aaf949b47 一致。
- **依据/备注**：year 越界（如 year{40000}，ISO [time.cal.year.members]/1 值未指定）不测
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
