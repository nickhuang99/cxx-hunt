# 01-weekday_indexed — weekday_indexed — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::weekday_indexed`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.wdidx] / [time.cal.wdidx.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：把「某月第 n 个星期几」封装为 weekday+index 对，供 month_weekday 与 year_month_weekday 组合。
- **用例**（`case.cpp`）：constexpr weekday{1}[3]；ok() 边界 index 0/6、weekday(7)->Sunday、weekday(8) !ok；index()/weekday()/==/流输出 Wed[2]。
- **实测**：case 三方 cc=0 run=0 md5 c0057a1683bcc979f016ebaafb397d04 一致。
- **依据/备注**：1-indexed weekday_indexed ok() 条件按 [time.cal.wdidx.members]/4: wd.ok() && 1<=index_<=5（index 0 与 6 均 !ok）
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
