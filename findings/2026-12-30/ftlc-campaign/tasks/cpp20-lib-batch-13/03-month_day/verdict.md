# 03-month_day — month_day — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::month_day`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.md] / [time.cal.md.members] / [time.cal.md.nonmembers]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示不指定年份的月-日组合，可再与 year 组合成 year_month_day（/ 运算符）。
- **用例**（`case.cpp`）：constexpr February/29；ok() 边界（Feb/30 !ok、Apr/31 !ok、Jan/0 !ok、Jan/31 ok；ISO 规定二月按 29 天判 ok）；弱序比较；流输出不含 valid 时走 "13 is not a valid month" 报文。
- **实测**：case 三方 cc=0 run=0 md5 c087fa2d7f132ad712cafc9da767c819 一致。
- **依据/备注**：ok() 对二月固定按 29 天（[time.cal.md.members]/4），与平闰年无关
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
