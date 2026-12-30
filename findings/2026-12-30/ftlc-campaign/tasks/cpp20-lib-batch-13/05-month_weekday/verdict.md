# 05-month_weekday — month_weekday — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::month_weekday`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.mwd] / [time.cal.mwd.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示不指定年份的「第 n 个星期几」，February/Tuesday[3] 由 month_weekday 组合。
- **用例**（`case.cpp`）：constexpr February/Tuesday[3]（cppreference/ISO 示例）；ok() 边界（index 0、month 13）；==；流输出 Mar/Tue[1]。
- **实测**：case 三方 cc=0 run=0 md5 8602675d15c426b5fd439fa1bc517e5e 一致。
- **依据/备注**：ok() = month.ok() && weekday_indexed.ok()（[time.cal.mwd.members]/4）
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
