# 02-ranges-greater-equal - std::ranges::greater_equal

**判定：支持**

- **feature**：std::ranges::greater_equal（P0896R4）
- **page**：cppreference `en/cpp/utility/functional/ranges/greater_equal.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/ranges/greater_equal.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
| clang | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
| ftlc | 0 | 0 | 3ca38348b7d7 | `1 1 0\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
