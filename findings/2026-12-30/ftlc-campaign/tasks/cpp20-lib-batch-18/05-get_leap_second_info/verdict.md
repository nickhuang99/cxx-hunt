# 05-get_leap_second_info — get_leap_second_info — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::get_leap_second_info`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/utc_clock/get_leap_second_info`；规范：ISO [time.clock.utc.nonmembers]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/get_leap_second_info.html
- **为什么引入**：查询任意 utc_time 的闰秒状态与累计闰秒数（不含 tzdb 依赖，数据表内嵌）。
- **用例**（`case.cpp`）：1972/2015/2016 三次闰秒边界（前一秒/闰秒内/后一秒）、1970 纪元、返回类型 static_assert。
- **实测**：case.cpp 三方 cc=0 run=0 md5 a706838b3d6ab017da31f447e2083ac1 一致（`L1972=1,1|L2015=1,26|0:0,26|1:1,27|2:0,27|epoch=0,0|`）。
- **依据/备注**：闰秒数据表数值与 gcc/clang 27 条一致（batch-13 03 亦同）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
