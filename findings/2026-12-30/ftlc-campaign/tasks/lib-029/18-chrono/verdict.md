# 18-chrono - <chrono> calendar types (std::chrono::year_month_day)

**判定：支持**

- **feature**：<chrono> calendar types (std::chrono::year_month_day)（N4861）
- **page**：cppreference `en/cpp/chrono.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 95a497a29ae8 | `ok=1 leap=1\n` |
| clang | 0 | 0 | 95a497a29ae8 | `ok=1 leap=1\n` |
| ftlc | 0 | 0 | 95a497a29ae8 | `ok=1 leap=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
