# 12-day — std::chrono::day (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::day · **paper**：P1466R3? · **page**：chrono/day
- **规范**：cppreference `cpp/chrono/day.html` + ISO `time.cal.day.members.html`, `time.cal.day.nonmembers.html`
- **为什么引入**：引入动机：历法日期语法的日字段（1..31），可与 month/year 用 operator/ 组合。
- **用例**：`case.cpp` — 三方一致：ok(0..35) 表、++/--/post、+days/-days、比较、+=、operator""d 经由 std::literals::chrono_literals。note: 探针里 `b - days{20}` 在 b=15 时溢出 unsigned（结果 unspecified/UB 边界），已改 b-days{5} 后三方一致。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：a5b8943d0b891299b66be131a36e2407; a5b8943d0b891299b66be131a36e2407; a5b8943d0b891299b66be131a36e2407
- **DIFF 探针**：无。
- **note（已知 #91，非本批 DIFF）**：ftlc 的 chrono 字面量 operator""d 声明在全局命名空间（chrono.hpp:974，无 std::literals::chrono_literals 命名空间包裹），所以不写 `using namespace std::chrono_literals;` 也能用 `15d`（gcc/clang 拒）；这是已知 #91「The standard library lives in the global namespace」家族，不重报。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
