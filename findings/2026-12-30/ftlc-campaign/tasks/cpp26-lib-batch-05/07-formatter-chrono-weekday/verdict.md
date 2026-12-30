# 07-formatter-chrono-weekday — 判定: 支持

**清单行**：`formatter` / `chrono/weekday/hash`（清单的 page 列写的是 weekday 目录；实际页 = std::formatter<std::chrono::weekday>，cppreference `chrono/weekday/formatter.html`，该页标 since C++20 —— 不是 C++26 新特性，作为清单第 7 行原样实测）
**为什么引入**：std::formatter<std::chrono::weekday> 让 chrono 日历类型走 std::format 的 chrono 格式说明（%A %a %u %w 等），替代 ostream 输出。
**本地文档**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/formatter.html ；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/ (time.format)

## 实测（-std=c++26 -O0，完整输出见 result.txt）
- case.cpp：std::format("{:%A}", weekday{3}) / "{:%a %u %w}" weekday{7} / "{:>9%a}" weekday{1}
- MATRIX: gcc_cc=0 clang_cc=1 ftlc_cc=0 gcc_run=0 clang_run=None ftlc_run=0 / STDOUT(gcc): a=[Wednesday] b=[Sun 7 0] c=[      Mon]~ md5=51e9ccc4cb19835837e639dbbc54528b
- ftlc 0.5.5：cc=0 run=0，输出与 gcc 逐字节相同（a=[Wednesday] b=[Sun 7 0] - clang 23.1.7 (+libstdc++11 headers)：cc=1 `fatal error: 'format' file not found`（libstdc++11 无 <format>，头文件限制）；**CTL**（clang23 + gcc16 headers）cc=0 输出同 gcc/ftlc
**FTM**：__cpp_lib_format ftlc=201907L gcc=202603L；__cpp_lib_chrono ftlc=201907L / gcc=202306L / clang=201611L（#701 家族，不另报）

**判定：支持**（ftlc 与 gcc 输出一致；clang 的缺失来自 libstdc++11 头，CTL 对照确认）
