# 09-month-weekday-last-operator-cmp - operator==(month_weekday_last)

**判定：支持**

- **feature**：operator==(month_weekday_last)（P1614R2 (C++20)）
- **page**：cppreference `en/cpp/chrono/month weekday last/operator cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month weekday last/operator cmp.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| clang | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| ftlc | 0 | 0 | fa1c53cfad89 | `1 0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-121-3tpyjw45。
