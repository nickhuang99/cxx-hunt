# 20-day-formatter - std::formatter<std::chrono::day>

**判定：支持**

- **feature**：std::formatter<std::chrono::day>（P2592R3 (C++23) / P1361R2）
- **page**：cppreference `en/cpp/chrono/day/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/formatter.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 84b049dbe12f | `05 05\n` |
| clang | 0 | 0 | 84b049dbe12f | `05 05\n` |
| ftlc | 0 | 0 | 84b049dbe12f | `05 05\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-119-ah1demyj。
