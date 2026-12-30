# 13-month — std::chrono::month (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::month · **paper**：P1466R3? · **page**：chrono/month
- **规范**：cppreference `cpp/chrono/month.html` + ISO `time.cal.month.nonmembers.html` [time.cal.month.nonmembers]/3 (Euclidean modulo)
- **为什么引入**：引入动机：月的字段类型（1..12，可持有 0..255）。
- **用例**：`case.cpp` — 三方一致：m∈[0,255] × n∈[-30,30] 的 `month{m}+months{n}` 全表 15606 组合对标准公式 0 差异；month-month 144 组全表；ok/++/--/month_day 构造。note: 超出 [0,255] 的 m（如 259）值 unspecified，ftlc 与 gcc 不同不记 DIFF。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：e1863edb15fce61c14ba246f8deddeec; e1863edb15fce61c14ba246f8deddeec; e1863edb15fce61c14ba246f8deddeec
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
