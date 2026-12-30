# 19-ranges-empty-view - std::ranges::empty_view / std::views::empty

**判定：支持**

- **feature**：std::ranges::empty_view / std::views::empty（P0896R4）
- **page**：cppreference `en/cpp/ranges/empty_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/empty_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4f74b5287e93 | `size=0 empty=1 bool=0 begin_end=1 data_null=1\n` |
| clang | 0 | 0 | 4f74b5287e93 | `size=0 empty=1 bool=0 begin_end=1 data_null=1\n` |
| ftlc | 0 | 0 | 4f74b5287e93 | `size=0 empty=1 bool=0 begin_end=1 data_null=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
