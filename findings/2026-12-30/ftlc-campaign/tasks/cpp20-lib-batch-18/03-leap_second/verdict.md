# 03-leap_second — leap_second — `-std=c++20 -O0`

**判定：ftlc-unsupported**

- **feature**：`std::chrono::leap_second`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/leap_second`；规范：ISO [time.zone.leap]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap_second.html
- **为什么引入**：tzdb.leap_seconds 里的闰秒插入对象：date() 与全套比较运算（含与 sys_time 比较）。
- **用例**（`case.cpp`）：get_tzdb().leap_seconds 全表：27 条、首尾 date()、== != < > <= >= <=>、与 sys_time 比较。
- **实测**：gcc/clang cc=0 run=0 md5 51fbd7c6e301491840b9f8ea5ddaccf3（`n=27|dates=78796800,1483228800|cmp=1111111|vs_sys=11|`）；ftlc cc=1 run=not_run：`FTLC does not support a time-zone database (time zones other than UTC)`。
- **依据/备注**：同 02：leap_second 在 unsupported 名单（unsupported.cpp:33）；ftlc 的闰秒数据表另有内嵌（chrono.hpp:832 __ftl_leap_second_at 27 条）但类本身不提供 → documented，不报 issue。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
