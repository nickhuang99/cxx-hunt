# 06-month_weekday_last — month_weekday_last — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::month_weekday_last`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.mwdlast] / [time.cal.mwdlast.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示不指定年份的「某月最后一个星期几」，March/Friday[last]。
- **用例**（`case.cpp`）：constexpr March/Friday[last]；month()/weekday_last()/ok()（month 13 !ok）/==；流输出 Mar/Tue[last]。
- **实测**：case 三方 cc=0 run=0 md5 1670de8f53126a695eecb06cc0599c8d 一致。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
