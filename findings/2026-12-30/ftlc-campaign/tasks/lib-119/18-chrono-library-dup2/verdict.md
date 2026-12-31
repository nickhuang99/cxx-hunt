# 18-chrono-library-dup2 - Date and time utilities (chrono page): calendars

**判定：拒绝**

- **feature**：Date and time utilities (chrono page): calendars（P0355R7 (C++20)）
- **page**：cppreference `en/cpp/chrono.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-119/18-chrono-library-dup2/case.cpp:5:26: error: invalid cast from type 'std::chrono::year_month_day' to type 'unsigned int'`
- clang error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-119/18-chrono-library-dup2/case.cpp:5:26: error: no matching conversion for C-style cast from 'year_month_day' to 'unsigned int'`
- ftlc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-119/18-chrono-library-dup2/case.cpp:5:36: error: cannot convert 'std::chrono::year_month_day' to 'unsigned int'`
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: weekday / month_day / year_month_day
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-119-ah1demyj。
