# 04-leap_second_info — leap_second_info — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::leap_second_info`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/utc_clock/leap_second_info`；规范：ISO [time.utc.info]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/leap_second_info.html
- **为什么引入**：get_leap_second_info 的返回结构：is_leap_second(bool) + elapsed(seconds)，说明某 UTC 时刻是否落在正闰秒内及自 1970 起累计闰秒数。
- **用例**（`case.cpp`）：字段类型/aggregate/trivially_copyable/default_constructible static_assert；聚合初始化；get_leap_second_info 返回类型检查；值初始化零值。
- **实测**：case.cpp 三方 cc=0 run=0 md5 cab200b7fab774120d176b75254ce825 一致（`a=0,0,16|b=0,27|z=0,0|`）。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
