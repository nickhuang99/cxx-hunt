# 18-from_stream_year_month — from_stream(year_month) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(year_month)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/year_month/from_stream`；规范：ISO [time.cal.ym.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/from_stream.html
- **为什么引入**：按格式串解析 year_month（%Y-%m、%Y %b）。
- **用例**（`case.cpp`）：2024-03、2024 Feb、2024 February、边界月份 13/0 非法、缺 year 失败、失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 f309688643c1537b75f5dbbbd6d98c68 一致（`ok=1,0,2024,3,1|b=0,2024,2|B=0,2024,2|m13=1,2001,2,1|m0=1|nomonthonly=1,2001,2|extra=0,2024,3|`）。
- **依据/备注**：extra=0（%F 多余 day 字段被接受）→ 已知 #776，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
