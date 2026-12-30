# 15-weekday — std::chrono::weekday (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::weekday · **paper**：P1466R3? · **page**：chrono/weekday
- **规范**：cppreference `cpp/chrono/weekday.html` + ISO `time.cal.wd.members.html`, `time.cal.wd.nonmembers.html`
- **为什么引入**：引入动机：星期的字段类型（0=Sunday..6=Saturday），可从 sys_days 构造。
- **用例**：`case.cpp` — 三方一致：c_encoding/iso_encoding/ok(0..7 而 weekday{7}→0)、从 sys_days（负到 -1000000、0、1970..9999 日）构造、±days 与差值、++/--、weekday[2]/weekday[last]。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：a31831e91a5bc10f52ce6d1324bbab11; a31831e91a5bc10f52ce6d1324bbab11; a31831e91a5bc10f52ce6d1324bbab11
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
