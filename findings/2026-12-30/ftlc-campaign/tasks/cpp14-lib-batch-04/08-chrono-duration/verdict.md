# 08-chrono-duration — 支持

**feature**：std::chrono::duration · **std**：C++11/14（[time.duration]）· **page**：chrono/duration
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration.html`；duration 是带编译期周期比（ratio）的时间量，C++14 让算术/比较/转换与 constexpr 无缝配合，避免手算单位。
- **用例**：`case.cpp`：duration_cast 截断、floating duration 隐式转换、混合单位加法结果是公共类型（毫秒）、自定义 ratio 单位、跨单位比较、zero/min/max、负时长、constexpr duration。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `81ddae02cde842476cccd79321c845ef` 三方一致 → **支持**。
- **探针**：`neg_narrow_conv.cpp`（milliseconds→seconds 隐式转换）三方 cc=1 都拒。
- **备注**：FTM `__cpp_lib_chrono` 在 ftlc 为 201907L（C++20 值；docs/differences.md「-std<c++26 编为 C++23」的同一 std-mode 处理）；gcc/clang 在 c++14 下不定义该宏。属 #701 家族（FTM 值/定义差异），不新报。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
