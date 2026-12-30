# 16-operator_slash — std::chrono::operator/ (calendar) (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::operator/ (calendar) · **paper**：P1466R3? · **page**：chrono/operator_slash
- **规范**：cppreference `cpp/chrono/operator_slash.html` + ISO `time.cal.*.nonmembers.html`
- **为什么引入**：引入动机：给日历类型一个 `year/month/day` 的惯用构造语法。
- **用例**：`case.cpp` — 三方一致：40 个重载（1..40）+ decltype 类型检查 + 三种日期顺序（y/m/d、m/d/y、d/m/y）全表通过；非法写法（5/April/2005 等）三方同拒。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：f532517a47413b4e591296b967d0bbcf; f532517a47413b4e591296b967d0bbcf; f532517a47413b4e591296b967d0bbcf
- **DIFF 探针**：无。
- **note（已知 #91）**：ftlc 的 operator""y/operator""d 在全局命名空间（无需 using namespace std::chrono_literals），属已知 #91 家族，不重报。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
