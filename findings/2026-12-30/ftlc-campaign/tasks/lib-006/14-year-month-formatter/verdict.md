# 14-year-month-formatter - std::formatter<std::chrono::year_month>

**判定：支持**

- **feature**：std::formatter<std::chrono::year_month>（P2592R3）
- **page**：cppreference `en/cpp/chrono/year_month/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/formatter.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 415e3dcaf10f | `[2025/Dec]\n` |
| clang | 0 | 0 | 415e3dcaf10f | `[2025/Dec]\n` |
| ftlc | 0 | 0 | 415e3dcaf10f | `[2025/Dec]\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
