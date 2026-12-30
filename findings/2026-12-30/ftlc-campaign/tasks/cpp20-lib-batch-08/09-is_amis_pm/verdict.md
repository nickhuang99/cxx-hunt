# 09-is_amis_pm — std::chrono::is_am / is_pm (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::is_am / is_pm · **paper**：P1466R3? · **page**：chrono/hour_fun
- **规范**：cppreference `cpp/chrono/hour_fun.html` + ISO `time.hour.*`
- **为什么引入**：引入动机：24 小时制小时转 am/pm 判定（时钟格式化工具）。
- **用例**：`case.cpp` — 三方一致：h=-1..24 全表 is_am/is_pm（0h..11h am、12h..23h pm、越界两者 false）。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：c3f5a60d6429bb21e93f1295b9d9ac76; c3f5a60d6429bb21e93f1295b9d9ac76; c3f5a60d6429bb21e93f1295b9d9ac76
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
