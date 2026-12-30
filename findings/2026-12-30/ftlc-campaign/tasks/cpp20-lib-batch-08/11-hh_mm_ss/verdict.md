# 11-hh_mm_ss — std::chrono::hh_mm_ss (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::hh_mm_ss · **paper**：P1466R3? · **page**：chrono/hh_mm_ss
- **规范**：cppreference `cpp/chrono/hh_mm_ss.html` + ISO `time.hms.overview.html`, `time.hms.members.html`（Table 132 fractional_width）
- **为什么引入**：引入动机：把 duration 拆成 时:分:秒[小数] 的「可读时间」结构（formatting 基础）。
- **用例**：`case.cpp` — 三方一致：fractional_width 全表（hours..ns、1/2、1/3、1/100、756/625→4）、precision 类型（含 1/756→us）、正/负 durations（-4083007ms 负号与各字段恒非负）、double duration（-2.75h、-3661.5s 的分解与 to_duration）、zero、explicit operator precision。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：d6975afd793962352f3f9146b0d9bd3e; d6975afd793962352f3f9146b0d9bd3e; d6975afd793962352f3f9146b0d9bd3e
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
