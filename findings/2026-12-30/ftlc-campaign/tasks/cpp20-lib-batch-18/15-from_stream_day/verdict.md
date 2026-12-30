# 15-from_stream_day — from_stream(day) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(day)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/day/from_stream`；规范：ISO [time.cal.day.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/from_stream.html
- **为什么引入**：按格式串解析 day（%d/%e）。
- **用例**（`case.cpp`）：%d 15/31、%e 5、边界 0/32 非法、失败不改目标、宽度「15x」留尾字符。
- **实测**：case.cpp 三方 cc=0 run=0 md5 81f99b679579ea3e60721ea67e0753b0 一致（`ok=1,0,15,1|d31=0,1|e=0,5|d0=1,9|d32=1,9|bad=1,9|left=0,15,120|extra=0,5|`）。
- **依据/备注**：extra=0（%F 多余字段被接受）→ 已知 #776，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
