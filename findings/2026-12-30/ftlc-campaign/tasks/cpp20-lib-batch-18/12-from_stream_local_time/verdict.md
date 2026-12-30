# 12-from_stream_local_time — from_stream(local_time) — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::from_stream(local_time)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/local_t/from_stream`；规范：ISO [time.clock.local]/5; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local_t/from_stream.html
- **为什么引入**：按格式串把输入流解析成 local_time<Duration>（忽略 %z 偏移）。
- **用例**（`case.cpp`）：%F %T（s/ms）、%Z abbrev、%z offset 不叠加、仅日期 %F、非法日期、失败不改目标。
- **实测**：case.cpp 三方 cc=0 run=0 md5 3603f253b8334ebb2334f057ba9f49d8 一致（`ok=1,0,1709640000|ms=0,1709640000500|z=0,UTC,1709640000|of=0,1709640000,180|date=0,1709596800|bad=1|nochange=1,777|`）。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
