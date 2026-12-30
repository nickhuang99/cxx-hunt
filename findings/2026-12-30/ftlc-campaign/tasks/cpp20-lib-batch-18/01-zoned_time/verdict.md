# 01-zoned_time — zoned_time — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::zoned_time`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/zoned_time`；规范：ISO [time.zone.zonedtime]; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/zoned_time.html
- **为什么引入**：把 time_zone 与 sys_time 绑定成「该时区的一个无歧义时刻」：get_sys_time/get_local_time/get_info/operator<< 与全套构造/赋值。
- **用例**（`case.cpp`）：默认构造(UTC,0)、zone+sys_time、名字构造、zone+local_time、operator=(sys_time/local_time)、operator sys_time / explicit local_time、拷贝/移动特性、operator==、operator<<；probe_nonutc.cpp 测非 UTC 区名（America/New_York）。
- **实测**：case.cpp 三方 cc=0 run=0 md5 4916edf97eaaf837d2ccb2df5080fcce 一致（`def=1,0|gt=100000,100000,0,0,UTC,1|name=1|lt=500|as=700|al=800|cv=100000,100000|tr=111|eq=1,0,1970-01-02 03:46:40 UTC|`）。
- **依据/备注**：probe_nonutc.cpp：`zoned_time<seconds>{"America/New_York"}` gcc/clang ok（ny_throw=0），ftlc 抛 runtime_error（ny_throw=1）—— ftlc 文档化限制 docs/differences.md:97「std::chrono knows only UTC」，不报 issue（与 batch-13 12-20 同族）。另：clang 23.1.7 对若干 zoned_time 推导语境内部断言崩溃（ASTContext::getTemplateTypeParmType Depth>=0，libstdc++ 16 的 requires 表达式），属 clang 缺陷，case.cpp 已避开该写法；gcc/ftlc 均 cc=0。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
- **附带探针**：`probe_nonutc.cpp`（非 UTC 区名：ftlc 抛异常 vs gcc/clang 用系统 tzdb；docs/differences.md:97 文档化限制，不计 DIFF）。
