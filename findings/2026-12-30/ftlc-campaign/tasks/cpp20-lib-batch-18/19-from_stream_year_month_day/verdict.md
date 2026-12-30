# 19-from_stream_year_month_day — from_stream(year_month_day) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(year_month_day)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/year_month_day/from_stream`；规范：ISO [time.cal.ymd.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day/from_stream.html
- **为什么引入**：按格式串解析 year_month_day（%F、%Y %b %d、%Y-%j、ISO 周历 %G-W%V-%u），并按日历校验。
- **用例**（`case.cpp`）：2024-03-05、2024 Jun 5、2024-02-29、非闰年 2-29、4-31、13 月、日 32 全部 failbit；%Y-%j 065→3/5；ISO 周 2020-W53-1→12/28；失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 f9ae2b49759e49e018e018eafd8f538a 一致（`ok=1,0,2024,3,5,1|b=0,6,5|leap=0,1|noleap=1|431=1|m13=1|d32=1|j=0,3,5|iso=0,12,28|nochange=1,2001,2,3|extra=0,3,5|`）。
- **依据/备注**：extra=0（%F %T 的时间字段被接受）→ 已知 #776，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
