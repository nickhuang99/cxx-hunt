# 12-header-string-view - <string_view> header

**判定：支持**

- **feature**：<string_view> header（N/A）
- **page**：cppreference `en/cpp/header/string_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/string_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6a9d7126380c | `2 y\n` |
| clang | 0 | 0 | 6a9d7126380c | `2 y\n` |
| ftlc | 0 | 0 | 6a9d7126380c | `2 y\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
