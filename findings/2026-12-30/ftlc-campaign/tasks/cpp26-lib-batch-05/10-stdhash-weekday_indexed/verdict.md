# 10-stdhash-weekday_indexed — 判定: DIFF

**特性**：std::hash<std::chrono::weekday_indexed> (via std::unordered_set)（P2592R3，C++26，[time.hash]，FTM `__cpp_lib_chrono 202306L`）
**为什么引入**：P2592R3 为 std::chrono 值类型（duration / time_point / day / month / year / weekday / weekday_indexed / weekday_last / year_month / month_day / month_weekday / year_month_weekday ...）加 std::hash 特化，使它们可作 unordered 容器键。
**本地文档**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday%20indexed/hash.html
**cppreference 原文**：`template<> struct hash<std::chrono::...>; (since C++26) ... This specialization is enabled. The operator() of this specialization is noexcept.`
**规范**：ISO C++26 [time.hash]（P2592R3）/ /mnt/sda3/diabloforum/cxx-2026-12-02/

## 实测（-std=c++26 -O0，三方差矩阵见 result.txt）
| 编译器 | compile rc | run rc | stdout |
|---|---|---|---|
MATRIX: gcc_cc=0 clang_cc=1 ftlc_cc=1 gcc_run=0 clang_run=None ftlc_run=None
STDOUT(gcc): size=2 has=1~h=1~ md5=c89eadc1371be64f14869e1a84f880cf
ERR1(ftlc): /home/nick/workspace/01a2c583-f0bb-73a8-bb40-51f465b08eca/findings/2026-12-30/ftlc-campaign/tasks/cpp26-lib-batch-05/10-stdhash-weekday_indexed/case.cpp:11:72: error: std::hash has no specialization for 'std::chrono::weekday_indexed'
- gcc 16.2.0: cc=0 run=0 输出 `size=2 has=1~h=1~ md5=c89eadc1371be64f14869e1a84f880cf`
- ftlc 0.5.5: cc=1 `std::hash has no specialization for std::chrono::...`（ftlc 内嵌库 prelude 的 std::hash 没有 chrono 特化）
- clang 23.1.7 (+libstdc++11 headers): cc=1（libstdc++11 没有 P2592R3 特化 — 头文件旧）；**CTL**（clang23 + gcc16 headers）cc=0 且输出与 gcc 逐字节一致 → gcc == clang(CTL) != ftlc
- 最小复现 min.cpp 见同目录（同根因 min.cpp，ftlc 同样 cc=1）。
**FTM**：__cpp_lib_chrono ftlc=201907L vs gcc=202306L（#701 家族，不另报）；本 DIFF 是功能缺失（编译被拒），不是宏值差。

**查重**：见 dedup-search.txt — 命中 GitHub #1342（open, 同根因 P2592R3 chrono hash 无特化）→ **known #1342, no new issue**。issue-draft.md 保留为证据记录。
**本轮 20 行汇总**：19 行 DIFF（全部是同一根因 #1342：std::hash 无 chrono 特化）+ 1 行 支持（07 formatter）。

**判定：DIFF**（gcc=clang(CTL) 接受并运行；ftlc 拒绝 → 缺 std::hash 特化；已知 #1342）
