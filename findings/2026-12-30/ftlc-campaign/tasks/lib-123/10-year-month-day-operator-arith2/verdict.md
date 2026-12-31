# 10-year-month-day-operator-arith2 - year_month_day + months / years / days

**判定：支持**

- **feature**：year_month_day + months / years / days（P1367R0 (C++20)）
- **page**：cppreference `en/cpp/chrono/year month day/operator arith 2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year month day/operator arith 2.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4ea22224f9a6 | `2024 4 15\n` |
| clang | 0 | 0 | 4ea22224f9a6 | `2024 4 15\n` |
| ftlc | 0 | 0 | 4ea22224f9a6 | `2024 4 15\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-123-ys5sf6jo。
