# p0092r1-chrono-rounding — 支持

**判定：支持**

- **规范**：P0092R1；cppreference chrono.html / chrono/duration.html；ISO [time.round]。
- **为什么引入**：C++17 前 chrono 只能 duration_cast（向零截断），缺少向下/向上/四舍五入的整数转换；P0092R1 补 floor/ceil/round（duration 与 time_point 重载）并设为 constexpr。
- **用例**：`case.cpp` 穿透性用例（典型用法 + 边界/反例）；`neg1.cpp` 负例。
- **实测**（-std=c++17 -O0）：compile: gcc=0 clang=0 ftlc=0；三方 run_rc=0，输出 md5 一致。
- **负例**：compile: gcc=1 clang=1 ftlc=1
- **FTM**：__cpp_lib_chrono：ftlc=201907L，gcc=201611L，clang=201611L（ftlc 更高为新值，非缺；不在 #701 报）
- **判定：支持**。
