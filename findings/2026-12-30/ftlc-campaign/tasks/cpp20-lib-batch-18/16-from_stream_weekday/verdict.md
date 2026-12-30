# 16-from_stream_weekday — from_stream(weekday) — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::chrono::from_stream(weekday)`（C++20，P0355R7；时钟相关另涉 P1466R3）
- **page**：cppreference `cpp/chrono/weekday/from_stream`；规范：ISO /mnt/sda3/diabloforum/cxx-2026-12-02/time.parse.html; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/from_stream.html
- **为什么引入**：按格式串解析 weekday（%a/%A/%u/%w，且日历格式可推导星期）。
- **用例**（`case.cpp`）：%a Tue、%A Sunday、%w 4、%u 7、边界 %w=8/%u=0 非法、名称 Funday 非法、日历推导 %F 与 %Y-%j；repro_min.cpp 同。
- **实测**：case.cpp 三方 cc=0 run=0，但输出不同：gcc/clang md5 4fec57ecb21d780115fe765b43b204de（`...|F=0,2|j=0,1|`），ftlc md5 824a5d93bdefefcd1e6bd5afc46a87a4（`...|F=1,0|j=1,0|`）。repro_min.cpp：gcc/clang `fail=0 wd=2 / fail2=0 wd2=1`，ftlc `fail=1 wd=0 / fail2=1 wd2=0`。
- **依据/备注**：**DIFF 依据**：ISO [time.parse] Table 134（%F ≡ %Y-%m-%d，%j 为年内日序；完整日期唯一确定 weekday）+ [time.cal.wd.nonmembers]/7（只有解析不出有效 weekday 才 failbit）。ftlc chrono.hpp:1599 的 __ftl_parse_store(weekday&) 只读 c.wd（仅 %a/%A/%u/%w 设置），不从日期推导 → rejects-valid。查重 0 命中（相似但不同：#776 反方向、#768 名称后随字母）→ 新 issue 候选，issue-draft.md。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
- **DIFF 附件**：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`（HP 复核后再提 issue）。
