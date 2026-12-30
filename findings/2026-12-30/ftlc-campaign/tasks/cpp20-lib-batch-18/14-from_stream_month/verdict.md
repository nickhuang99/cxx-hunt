# 14-from_stream_month — from_stream(month) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(month)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/month/from_stream`；规范：ISO [time.cal.month.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/from_stream.html
- **为什么引入**：按格式串解析 month（%m 数字、%b/%B 名称）。
- **用例**（`case.cpp`）：%m 12、%B June/December、%b Jun、边界 0/13 非法、非法名称、失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 908d168e2f0d3b1446f4a7b3a5b579d2 一致（`ok=1,0,12,1|B=0,6|b=0,6|Dec=0,12|m0=1,7|m13=1,7|bad=1,7|B13=1|extra=0,3|`）。
- **依据/备注**：extra=0（%Y-%m 的多余 year 被接受）→ 已知 #776，不重报。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
