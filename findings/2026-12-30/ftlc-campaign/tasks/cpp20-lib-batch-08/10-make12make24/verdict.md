# 10-make12make24 — std::chrono::make12 / make24 (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::make12 / make24 · **paper**：P1466R3? · **page**：chrono/hour_fun
- **规范**：cppreference `cpp/chrono/hour_fun.html` + ISO `time.hour.*`
- **为什么引入**：引入动机：12/24 小时制互转（时钟格式化工具）。
- **用例**：`case.cpp` — 三方一致：make12 0..23 全表（0→12,13→1）；make24 1..12 × pm 全表（12am→0,12pm→12）。note: 越界入参（h=13 等）标准说 unspecified，ftlc/gcc 结果不同不记 DIFF。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：b4d15d5e0142b359b68e433da52c1a79; b4d15d5e0142b359b68e433da52c1a79; b4d15d5e0142b359b68e433da52c1a79
- **DIFF 探针**：无。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
