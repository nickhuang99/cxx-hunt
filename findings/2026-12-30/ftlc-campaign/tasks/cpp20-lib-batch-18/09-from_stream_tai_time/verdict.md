# 09-from_stream_tai_time — from_stream(tai_time) — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::chrono::from_stream(tai_time)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/tai_clock/from_stream`；规范：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/time.clock.tai.nonmembers.html; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/tai_clock/from_stream.html
- **为什么引入**：按格式串把输入流解析成 tai_time<Duration>。
- **用例**（`case.cpp`）：from_stream(tai_time<seconds>) %F %T、milliseconds 小数秒、非法日期、失败不改目标、parse 操纵器；repro_min.cpp。
- **实测**：gcc/clang cc=0 run=0 md5 6603006cd833153730be588aa07d8850（`ok=1,0,2088331200|ms=0,2088331200250|bad=1|nochange=1,777|parse=0,2088331200|`）；ftlc cc=1：`no matching function for call to from_stream(..., time_point<tai_clock, ...>&, ...)`。repro_min.cpp 同。
- **依据/备注**：**DIFF 依据**：ISO [time.clock.tai.nonmembers]/3；同 08 根因（缺 __ftl_parse_store 重载）；查重 0 命中 → 与 08 合一个 issue-draft.md。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
