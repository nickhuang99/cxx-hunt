# 03-duration-values - std::chrono::duration_values

**判定：支持**

- **feature**：std::chrono::duration_values（N3337 (C++11)）
- **page**：cppreference `en/cpp/chrono/duration values.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration values.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | aa4ae2050f20 | `0 2147483647 -2147483648\n` |
| clang | 0 | 0 | aa4ae2050f20 | `0 2147483647 -2147483648\n` |
| ftlc | 0 | 0 | aa4ae2050f20 | `0 2147483647 -2147483648\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-120-f_gc573d。
