# 01-inplace-vector-swap2 - std::swap(std::inplace_vector)

**判定：支持**

- **feature**：std::swap(std::inplace_vector)（P0843R14）
- **page**：cppreference `en/cpp/container/inplace_vector/swap2.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/inplace_vector/swap2.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 64660ead1827 | `3 2 3 1\n` |
| clang | 0 | 0 | 64660ead1827 | `3 2 3 1\n` |
| ftlc | 0 | 0 | 64660ead1827 | `3 2 3 1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
