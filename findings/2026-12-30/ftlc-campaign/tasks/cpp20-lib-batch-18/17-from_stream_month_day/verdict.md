# 17-from_stream_month_day — from_stream(month_day) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(month_day)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/month_day/from_stream`；规范：ISO [time.cal.md.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month_day/from_stream.html
- **为什么引入**：按格式串解析 month_day（%m/%d、%b %d），按 ISO month_day.ok()（2 月按 29 天）校验。
- **用例**（`case.cpp`）：12/31、Feb 29、February 29、边界 02/30、04/31、00/10、13/01 非法、失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 8164b5d9af4d06df5018242b597ca0a1 一致（`ok=1,0,12,31,1|feb29=0,2,29,1|Feb29=0,1|230=1,9,9|431=1,9,9|010=1,9,9|m13=1|extra=0,3,5|`）。
- **依据/备注**：extra=0（%F 多余 year 字段被接受）→ 已知 #776，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
