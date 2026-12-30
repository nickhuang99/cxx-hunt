# 10-ranges-lazy-split-view - std::ranges::lazy_split_view

**判定：支持**

- **feature**：std::ranges::lazy_split_view（P2210R2）
- **page**：cppreference `en/cpp/ranges/lazy_split_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/lazy_split_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 3b08fbf55ea2 | `4 4 7\n3\n` |
| clang | 0 | 0 | 3b08fbf55ea2 | `4 4 7\n3\n` |
| ftlc | 0 | 0 | 3b08fbf55ea2 | `4 4 7\n3\n` |
- **三方同输出**：true
- **备注**：lazy_split ',' on 'a,bb,,c' -> 4 pieces/4 chars; multi-char pattern string_view '--' -> 3 pieces
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
