# 13-from_stream_year — from_stream(year) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(year)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/year/from_stream`；规范：ISO [time.cal.year.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/from_stream.html
- **为什么引入**：按格式串解析 year（%Y/%y/%C）。
- **用例**（`case.cpp`）：%Y、%y 两位年 69 分界（68→2068、69→1969）、%C %y 组合、%4Y 宽度（留尾字符）、非法输入不改目标、前导空格失败。
- **实测**：case.cpp 三方 cc=0 run=0 md5 855bc09c80a99a0fac345dab71e0f2c9 一致（`ok=1,0,2024,1|y2=0,2024|y68=0,2068|y69=0,1969|y24=0,2024|cy=0,2024|w4=0,2024,53|bad=1,1999|sp=1,1999|extra=0,2024|`）。
- **依据/备注**：extra=0：%Y-%m 解析到 year 时多余字段被接受（ISO [time.parse]/16 要求 failbit）→ 已知 open #776（同方向），不重报。另有负数世纪 %3C/负年已知 #742。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
