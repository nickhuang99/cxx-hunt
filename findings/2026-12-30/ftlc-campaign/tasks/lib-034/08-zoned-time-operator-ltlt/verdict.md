# 08-zoned-time-operator-ltlt - std::chrono::zoned_time operator<<

**判定：支持**

- **feature**：std::chrono::zoned_time operator<<（P1614R2）
- **page**：cppreference `en/cpp/chrono/zoned_time/operator_ltlt.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/zoned_time/operator_ltlt.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4b9245770528 | `[1970-01-01 00:00:00 UTC]\n` |
| clang | 0 | 0 | 4b9245770528 | `[1970-01-01 00:00:00 UTC]\n` |
| ftlc | 0 | 0 | 4b9245770528 | `[1970-01-01 00:00:00 UTC]\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
