# 04-month_day_last — month_day_last — `-std=c++20 -O0`

**判定：支持**

- **feature**：`std::chrono::month_day_last`（C++20，P0355R7）
- **规范**：ISO 草案 [time.cal.mdlast] / [time.cal.mdlast.members]（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/`。
- **为什么引入**：表示「某月最后一天」，用于 year_month_day_last 与 month/last 组合。
- **用例**（`case.cpp`）：constexpr February/last；month()/ok()/比较；流输出 Feb/last；反例 n01neg.cpp（month_day_last m = month{2}; 拷贝初始化，三方 cc=1，ctor 是 explicit）。
- **实测**：case 三方 cc=0 run=0 md5 143ddec78dc1d7df6f762b8956d20cff 一致；n01neg 三方 cc=1。
- **依据/备注**：—
- **FTM**：`__cpp_lib_chrono` ftlc 201907L == gcc 201907L（本批无 FTM 差异；如涉 #701 已归并，不重报）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) ; `uname -sr`: Linux 5.15.0-185-generic ; -std=c++20 -O0 ; TZ=UTC
