# 01-ranges-basic-istream-view - std::ranges::basic_istream_view / views::istream (ranges)

**判定：支持**

- **feature**：std::ranges::basic_istream_view / views::istream (ranges)（P0896R4）
- **page**：cppreference `en/cpp/ranges/basic_istream_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/basic_istream_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | c64916c052fa | `3 60 2 15\n` |
| clang | 0 | 0 | c64916c052fa | `3 60 2 15\n` |
| ftlc | 0 | 0 | c64916c052fa | `3 60 2 15\n` |
- **三方同输出**：true
- **备注**：istringstream '10 20 30 x' stops on non-int; views::istream<int>(in2) alias
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
