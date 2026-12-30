# 11-year-month-day-last-hash - std::hash<std::chrono::year_month_day_last>

**判定：DIFF**

- **feature**：std::hash<std::chrono::year_month_day_last>（P2592R3）
- **page**：cppreference `en/cpp/chrono/year_month_day_last/hash.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day_last/hash.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4439a7a296ee | `1 1\n` |
| clang | 0 | 0 | 4439a7a296ee | `1 1\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/11-year-month-day-last-hash/case.cpp:5:47: error: std::hash has no specialization for 'std::chrono::year_month_day_last'`
- **三方同输出**：false
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

- **查重**：known #1342（C++26: std::hash has no specialization for std::chrono value classes (P2592R3)）— 不重提，见 dedup-search.txt / issue-draft 不新建
