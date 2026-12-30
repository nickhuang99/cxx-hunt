# 08-from_stream_utc_time — from_stream(utc_time) — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::chrono::from_stream(utc_time)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/utc_clock/from_stream`；规范：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/time.clock.utc.nonmembers.html; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/from_stream.html
- **为什么引入**：按格式串把输入流解析成 utc_time<Duration>。
- **用例**（`case.cpp`）：from_stream(utc_time<seconds>) %F %T、utc_time<milliseconds> 小数秒、非法日期、失败不改目标、parse 操纵器同路径；repro_min.cpp 最小复现。
- **实测**：gcc/clang cc=0 run=0 md5 56faaccdecc69db8635d349bdfc6ca04（`ok=1,0,1709640027|ms=0,1709640027250|bad=1|nochange=1,777|parse=0,1709640027|`）；ftlc cc=1 run=not_run：`no matching function for call to from_stream(..., time_point<utc_clock, ...>&, ...)`（requires-clause 不满足）。repro_min.cpp：ftlc cc=1、gcc/clang cc=0。
- **依据/备注**：**DIFF 依据**：ISO [time.clock.utc.nonmembers]/3 规定 from_stream(…, utc_time<Duration>&, …) 存在；ftlc chrono.hpp:1578-1590 只给 system_clock 与 local_t 写了 __ftl_parse_store，utc/tai/gps/file 四种 time_point 全缺（from_stream 约束在 __ftl_parse_store 上 → SFINAE 掉）。同根因 08/09/10/11；查重 0 命中（dedup-search.txt）→ 新 issue 候选，issue-draft.md。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
