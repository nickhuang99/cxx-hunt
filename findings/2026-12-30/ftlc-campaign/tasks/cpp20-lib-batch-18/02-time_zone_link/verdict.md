# 02-time_zone_link — time_zone_link — `-std=c++20 -O0`

**判定：ftlc-unsupported**

- **feature**：`std::chrono::time_zone_link`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/time_zone_link`；规范：ISO [time.zone.link]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_zone_link.html
- **为什么引入**：tzdb 中「时区别名」对象的只读视图：name()/target() 与 ==/<=>。
- **用例**（`case.cpp`）：get_tzdb().links 全表遍历：非空、self 比较、<=>0、首条 Africa/Asmera->Africa/Asmara；gcc/clang 有 151 条 link。
- **实测**：gcc/clang cc=0 run=0 md5 28cf19c0a378e21e976409f040fd0857（`links=151|nonempty=1 self=1 cmp=1|first=Africa/Asmera->Africa/Asmara|`）；ftlc cc=1 run=not_run：`error: FTLC does not support a time-zone database (time zones other than UTC)`。
- **依据/备注**：ftlc unsupported 名单含 tzdb/tzdb_list/get_tzdb/get_tzdb_list/reload_tzdb/remote_version/time_zone_link/leap_second（src/front/unsupported.cpp:32-33），文档化限制 docs/differences.md:97 → ftlc-unsupported，不报 issue（与 batch-13 09-11 同族）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
