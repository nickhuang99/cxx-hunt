# 02-clock_cast — std::chrono::clock_cast (C++20)

**判定：DIFF**（正例 case.cpp 三方一致；repro_min.cpp: 双重可转换 clock 的 clock_cast 歧义 gcc=clang 拒，ftlc 接受并运行 → 候选新 issue，见 issue-draft.md）

- **feature**：std::chrono::clock_cast · **paper**：P1466R3? (C++20 chrono clock_cast) · **page**：chrono/clock_cast
- **规范**：cppreference `cpp/chrono/clock_cast.html` + ISO `time.clock.cast.fn.html` [time.clock.cast.fn]/2 Mandates: unique best conversion
- **为什么引入**：引入动机：在任意 Clock 时间点间转换，用 system_clock/utc_clock 当媒介；[time.clock.cast.fn]/2 明确要求唯一最佳转换，否则程序 ill-formed。
- **用例**：`case.cpp` — 正例 case.cpp：sys_days 2024-03-15 出发 clock_cast→utc/tai/gps/system 往返，三方同输出。**DIFF**：repro_min.cpp —— 自定义 src_clock 同时有 to_sys+to_utc、dst_clock 同时有 from_sys+from_utc 时，gcc/clang 以 static_assert「clock_cast requires a unique best conversion」拒（cc=1），ftlc cc=0 静默采纳一条路径并运行（见 issue-draft.md，候选新 issue，查重 0 命中）
- **实测**：**判定：DIFF**（正例 case.cpp 三方一致；repro_min.cpp: 双重可转换 clock 的 clock_cast 歧义 gcc=clang 拒，ftlc 接受并运行 → 候选新 issue，见 issue-draft.md）
- **diff/md5**：af9368fcba4e82e682c8f055cf837c45; af9368fcba4e82e682c8f055cf837c45; af9368fcba4e82e682c8f055cf837c45
- **DIFF**：`repro_min.cpp`（src_clock 同时 to_sys+to_utc、dst_clock 同时 from_sys+from_utc）→ gcc_cc=1 clang_cc=1（static_assert "clock_cast requires a unique best conversion"），**ftlc_cc=0** 并输出 0；依据 [time.clock.cast.fn]/2「Among the well-formed clock time conversion expressions there is a unique best expression」Mandates。查重见 dedup-search.txt（`clock_cast` / `clock_cast ambiguous` / `clock_time_conversion` 均 total 0）→ issue-draft.md。
- **FTM**：ftlc/gcc16/clang23 的 `__cpp_lib_chrono` 均为 201907L（未发现 chrono 相关 FTM 差异；#701 不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (GCC16 libstdc++ headers, -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
