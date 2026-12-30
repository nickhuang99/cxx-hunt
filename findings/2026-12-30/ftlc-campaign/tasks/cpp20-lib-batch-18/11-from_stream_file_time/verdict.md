# 11-from_stream_file_time — from_stream(file_time) — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::chrono::from_stream(file_time)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/file_clock/from_stream`；规范：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/time.clock.file.nonmembers.html; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file_clock/from_stream.html
- **为什么引入**：按格式串把输入流解析成 file_time<Duration>（经 file_clock::from_sys）。
- **用例**（`case.cpp`）：from_stream(file_time<seconds>) %F %T、milliseconds 小数秒、非法日期、失败不改目标、parse 操纵器；repro_min.cpp。
- **实测**：gcc/clang cc=0 run=0 md5 490ce6a166d31241302b38771d1c1e8a（`ok=1,0,-4728024000|ms=0,-4728023999750|bad=1|nochange=1,777|parse=0,-4728024000|`）；ftlc cc=1：`no matching function for call to from_stream(..., time_point<file_clock, ...>&, ...)`。repro_min.cpp 同。
- **依据/备注**：**DIFF 依据**：ISO [time.clock.file.nonmembers]/2；同 08 根因；查重 0 命中 → 与 08 合一个 issue-draft.md。file_clock epoch 未指定（[time.clock.file.overview]/1），绝对值 -4728024000 是 GCC16 口径，但编译拒绝是标准层面的事实。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
