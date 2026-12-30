# 04-ymwl-operator-arith2 - std::chrono::year_month_weekday_last + months / years

**判定：支持**

- **feature**：std::chrono::year_month_weekday_last + months / years（P1614R2）
- **page**：cppreference `en/cpp/chrono/year_month_weekday_last/operator_arith_2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month_weekday_last/operator_arith_2.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0632e422c9e8 | `2024 3 5 2025\n` |
| clang | 0 | 0 | 0632e422c9e8 | `2024 3 5 2025\n` |
| ftlc | 0 | 0 | 0632e422c9e8 | `2024 3 5 2025\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
