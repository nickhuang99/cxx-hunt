# 09-zoned-time-formatter - std::formatter<std::chrono::zoned_time>

**判定：支持**

- **feature**：std::formatter<std::chrono::zoned_time>（P2592R3）
- **page**：cppreference `en/cpp/chrono/zoned_time/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/zoned_time/formatter.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ebb6d2c35770 | `[1970-01-01 00:00:00 UTC]` |
| clang | 0 | 0 | ebb6d2c35770 | `[1970-01-01 00:00:00 UTC]` |
| ftlc | 0 | 0 | ebb6d2c35770 | `[1970-01-01 00:00:00 UTC]` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
