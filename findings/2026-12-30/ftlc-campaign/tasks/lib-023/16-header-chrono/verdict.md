# 16-header-chrono - header/chrono

**判定：支持**

- **feature**：header/chrono（P0355R7）
- **page**：cppreference `en/cpp/header/chrono.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/chrono.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 5c2c1fc3bc89 | `ymd=2023-3-15 ok=1\ndays=19431\nwd=3 c_encoding=3 iso=3\nsplit=2023 3 15\ntp=0\nhms=2 3 4\nyme=2024 2 29 ok=1\nymw=1 1\nlast=29\nwk=3\ndur=5400\nmonthday=10 5\nmdo=0\nym=202` |
| clang | 0 | 0 | 5c2c1fc3bc89 | `ymd=2023-3-15 ok=1\ndays=19431\nwd=3 c_encoding=3 iso=3\nsplit=2023 3 15\ntp=0\nhms=2 3 4\nyme=2024 2 29 ok=1\nymw=1 1\nlast=29\nwk=3\ndur=5400\nmonthday=10 5\nmdo=0\nym=202` |
| ftlc | 0 | 0 | 5c2c1fc3bc89 | `ymd=2023-3-15 ok=1\ndays=19431\nwd=3 c_encoding=3 iso=3\nsplit=2023 3 15\ntp=0\nhms=2 3 4\nyme=2024 2 29 ok=1\nymw=1 1\nlast=29\nwk=3\ndur=5400\nmonthday=10 5\nmdo=0\nym=202` |
- **三方同输出**：true
- **备注**：<chrono>: year_month_day (ok, sys_days round trip, weekday), year_month_day_last, year_month_weekday, hh_mm_ss, years{1}/days{1}, duration arithmetic, month_day ok, year_month months{13} rollover.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
