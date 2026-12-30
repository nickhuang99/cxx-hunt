# 13-countl-zero - std::countl_zero

**判定：支持**

- **feature**：std::countl_zero（P0556R3）
- **page**：cppreference `en/cpp/numeric/countl_zero.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/countl_zero.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 92dfb7ceb5a0 | `31 32 0\n` |
| clang | 0 | 0 | 92dfb7ceb5a0 | `31 32 0\n` |
| ftlc | 0 | 0 | 92dfb7ceb5a0 | `31 32 0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
