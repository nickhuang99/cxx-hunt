# 02-system-clock-operator-ltlt - std::chrono::operator<<(sys_time)

**判定：支持**

- **feature**：std::chrono::operator<<(sys_time)（P1367R0 (C++20)）
- **page**：cppreference `en/cpp/chrono/system clock/operator ltlt.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/system clock/operator ltlt.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 95779009adcc | `1970-01-01 00:00:00\n` |
| clang | 0 | 0 | 95779009adcc | `1970-01-01 00:00:00\n` |
| ftlc | 0 | 0 | 95779009adcc | `1970-01-01 00:00:00\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-122-e578ybjn。
