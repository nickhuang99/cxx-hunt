# 12-year-month-day-last-hash-enabled - std::hash<std::chrono::year_month_day_last> (enabled)

**判定：拒绝**

- **feature**：std::hash<std::chrono::year_month_day_last> (enabled)（P2592R3）
- **page**：cppreference `en/cpp/chrono/year_month_day_last/hash.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_day_last/hash.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/12-year-month-day-last-hash-enabled/case.cpp:5:8: error: 'unordered_multiset' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/12-year-month-day-last-hash-enabled/case.cpp:5:8: error: no member named 'unordered_multiset' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/12-year-month-day-last-hash-enabled/case.cpp:4:68: error: 'std::hash' does not name a type`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
