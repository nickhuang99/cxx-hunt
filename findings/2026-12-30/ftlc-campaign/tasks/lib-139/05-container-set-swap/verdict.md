# 05-container-set-swap - std::set::swap

**判定：支持**

- **feature**：std::set::swap（N3337）
- **page**：cppreference `en/cpp/container/set/swap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set/swap.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 728d1798a8f3 | `a=1 b=2 a0=9 b0=1\n` |
| clang | 0 | 0 | 728d1798a8f3 | `a=1 b=2 a0=9 b0=1\n` |
| ftlc | 0 | 0 | 728d1798a8f3 | `a=1 b=2 a0=9 b0=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
