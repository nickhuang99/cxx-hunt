# 14-ranges-elements-view - std::ranges::elements_view

**判定：支持**

- **feature**：std::ranges::elements_view（P0896R4）
- **page**：cppreference `en/cpp/ranges/elements_view.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/elements_view.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | bd5e3d9d9147 | `3 11\n6\nab\n` |
| clang | 0 | 0 | bd5e3d9d9147 | `3 11\n6\nab\n` |
| ftlc | 0 | 0 | bd5e3d9d9147 | `3 11\n6\nab\n` |
- **三方同输出**：true
- **备注**：elements<1> on vector<pair<int,string>> sums size; elements<0> on tuple<int,char> via views::elements
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
