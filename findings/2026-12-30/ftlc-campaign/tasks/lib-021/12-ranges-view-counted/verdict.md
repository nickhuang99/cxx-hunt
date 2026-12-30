# 12-ranges-view-counted - std::views::counted / counted_iterator

**判定：支持**

- **feature**：std::views::counted / counted_iterator（P0896R4）
- **page**：cppreference `en/cpp/ranges/view_counted.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/view_counted.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9a2c2c623383 | `3 6 1\n2 2\n` |
| clang | 0 | 0 | 9a2c2c623383 | `3 6 1\n2 2\n` |
| ftlc | 0 | 0 | 9a2c2c623383 | `3 6 1\n2 2\n` |
- **三方同输出**：true
- **备注**：views::counted(iter,3) is random_access; std::counted_iterator count()/deref
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
