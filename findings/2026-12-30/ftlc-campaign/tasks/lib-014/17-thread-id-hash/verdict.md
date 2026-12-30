# 17-thread-id-hash - std::hash<std::thread::id>

**判定：支持**

- **feature**：std::hash<std::thread::id>（N/A）
- **page**：cppreference `en/cpp/thread/thread/id/hash.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/thread/id/hash.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4dde100d6c77 | `same=1 stable=1 set=1\n` |
| clang | 0 | 0 | 4dde100d6c77 | `same=1 stable=1 set=1\n` |
| ftlc | 0 | 0 | 4dde100d6c77 | `same=1 stable=1 set=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
