# 14-year — std::chrono::year (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::year · **paper**：P1466R3? · **page**：chrono/year
- **规范**：cppreference `cpp/chrono/year.html` + ISO `time.cal.year.members.html`, `time.cal.year.nonmembers.html`
- **为什么引入**：引入动机：年的字段类型（[-32767,32767]，proleptic Gregorian）。
- **用例**：`case.cpp` — 三方一致：is_leap（含负年 -400/-100/-4）、ok 边界（±32767 内 true，±32768 false 且 min/max）、++/--、±year、加减 years、差值、比较。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：3d47d64808504008665b026d2bc9761b; 3d47d64808504008665b026d2bc9761b; 3d47d64808504008665b026d2bc9761b
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
