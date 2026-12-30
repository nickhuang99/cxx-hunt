# 08-last_spec — last_spec / last — `-std=c++20 -O0`

**判定：DIFF**

- **feature**：`std::chrono::last_spec / last`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.last]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：last_spec 是 last 标记的类型，供 month/last、weekday[last] 等组合表示「最后一个」。
- **用例**（`case.cpp`）：case：last_spec{} 直接初始化、拷贝构造、month/last、weekday[last] 三方一致；DIFF 证据：repro_min.cpp / n01neg.cpp（`last_spec s = {};` gcc/clang cc=1、ftlc cc=0），probe_aggr.cpp（static_assert(!is_aggregate_v<last_spec>) gcc/clang cc=0、ftlc cc=1）。
- **实测**：case 三方 cc=0 run=0 md5 4013db86fdd50380f3557369dc7353fe 一致；DIFF 见 repro_min.cpp/result.txt。
- **依据/备注**：**DIFF 依据**：ISO [time.cal.last] 规定 `struct last_spec { explicit last_spec() = default; };` —— 显式默认构造函数使 `last_spec s = {};` 拷贝初始化非法且 last_spec 不是聚合；ftlc `src/rt/prelude/chrono.hpp:457` 写成 `struct last_spec {};`（无任何构造函数），故 ftlc 接受拷贝初始化且 is_aggregate=1。cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/last_spec.html`；ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/time.cal.last.html`。查重见 dedup-search.txt（0 命中；#1234 是 is_aggregate 的相反方向、#701 仅 FTM）。
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
