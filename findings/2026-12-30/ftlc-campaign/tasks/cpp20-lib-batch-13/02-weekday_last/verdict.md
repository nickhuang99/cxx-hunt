# 02-weekday_last — weekday_last — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::weekday_last`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.wdlast] / [time.cal.wdlast.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示「某月的最后一个星期几」，是 month_weekday_last / year_month_weekday_last 的构件。
- **用例**（`case.cpp`）：constexpr weekday{5}[last]；显式 ctor；weekday(7)->Sunday、weekday(9) !ok；==；流输出 Fri[last]；反例 n01neg.cpp（weekday_last wl = weekday{5}; 拷贝初始化，三方 cc=1）。
- **实测**：case 三方 cc=0 run=0 md5 49dcd72bac829e34bd2a6d3038681823 一致；n01neg 三方 cc=1。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
