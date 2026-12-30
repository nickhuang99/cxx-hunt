# 06-ranges-take-view - std::ranges::take_view

**判定：支持**

- **feature**：std::ranges::take_view（P0896R4）
- **page**：cppreference `en/cpp/ranges/take_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/take_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f40bb3da0eb5 | `3 6 5 3 5\n` |
| clang | 0 | 0 | f40bb3da0eb5 | `3 6 5 3 5\n` |
| ftlc | 0 | 0 | f40bb3da0eb5 | `3 6 5 3 5\n` |
- **三方同输出**：true
- **备注**：take(3) of 5; take(10) clamps; take_view::size(), base()
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
