# 02-ranges-all-view - std::views::all / all_view

**判定：支持**

- **feature**：std::views::all / all_view（P0896R4）
- **page**：cppreference `en/cpp/ranges/all_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/all_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | e179a3c202a9 | `10 4 2\n` |
| clang | 0 | 0 | e179a3c202a9 | `10 4 2\n` |
| ftlc | 0 | 0 | e179a3c202a9 | `10 4 2\n` |
- **三方同输出**：true
- **备注**：all(lvalue) -> ref_view; all(rvalue) -> owning_view; lvalue mutation visible through view
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
