# 03-is_clock — std::chrono::is_clock / is_clock_v (C++20)

**判定：支持**（三方同 rc、同输出）

- **feature**：std::chrono::is_clock / is_clock_v · **paper**：P1466R3? (C++20) · **page**：chrono/is_clock
- **规范**：cppreference `cpp/chrono/is_clock.html` + ISO `time.traits.is.clock.html` [time.traits.is.clock]/1 + `time.clock.req.html`
- **为什么引入**：引入动机：C++20 给 Clock 概念一个类型 trait（满足 Cpp17Clock 最小条件）。
- **用例**：`case.cpp` — 三方一致：system/steady/utc/tai/gps/file 与自定义 my_clock 为 true；无 now() 的 no_now、int、duration<int,exa>、local_t 为 false。note: 探针 `is_steady` 为非 const bool 或 `now()` 返回非 time_point 的 clock（is_clock 标准称 result unspecified）gcc/clang=false 而 ftlc=true，按标准属 unspecified，不计 DIFF。
- **实测**：**判定：支持**（三方同 rc、同输出）
- **diff/md5**：750237efabc4a58c024cc259d23a50af; 750237efabc4a58c024cc259d23a50af; 750237efabc4a58c024cc259d23a50af
- **DIFF 探针**：无。
- **note（非 DIFF）**：is_clock 对「is_steady 为非 const bool / now() 返回非 time_point」的实现判定标准明说 unspecified（[time.traits.is.clock]/1 note）；探针实测 ftlc=true 而 gcc/clang=false，不计 DIFF。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
