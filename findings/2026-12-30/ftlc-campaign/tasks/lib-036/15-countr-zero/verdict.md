# 15-countr-zero - std::countr_zero

**判定：支持**

- **feature**：std::countr_zero（P0556R3）
- **page**：cppreference `en/cpp/numeric/countr_zero.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/countr_zero.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 95b63f80ef35 | `3 32 4\n` |
| clang | 0 | 0 | 95b63f80ef35 | `3 32 4\n` |
| ftlc | 0 | 0 | 95b63f80ef35 | `3 32 4\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
