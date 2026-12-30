# 07-from_stream_sys_time — from_stream(sys_time) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(sys_time)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/system_clock/from_stream`；规范：ISO [time.clock.system.nonmembers]/6; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/system_clock/from_stream.html
- **为什么引入**：按格式串把输入流解析成 sys_time<Duration>（%F %T %z %Z、小数秒按 Duration 精度）。
- **用例**（`case.cpp`）：%F %T(s/millis/nanos)、仅日期 %F、%z 正负偏移输出、%Z abbrev；闰年/非闰年 2-29、13 月、24 时、%S=60 边界；失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 a092ad1e1e3b4c9cdf8b8c5112246c1d 一致（`ok=1,0,1709640000|date=0,1709596800|ms=0,1709640000123|ns=0,1709640000123456789|zo=0,1709632800,120,America/New_York|neg=0,1709659800,-330|leap=0|noleap=1|m13=1|h24=1|nochange=1,777|s60=1|`）。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
