# 02-container - containers library: vector/list/map basics

**判定：支持**

- **feature**：containers library: vector/list/map basics（N/A）
- **page**：cppreference `en/cpp/container.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 312b7f885dfb | `3 2 2 8\n` |
| clang | 0 | 0 | 312b7f885dfb | `3 2 2 8\n` |
| ftlc | 0 | 0 | 312b7f885dfb | `3 2 2 8\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
