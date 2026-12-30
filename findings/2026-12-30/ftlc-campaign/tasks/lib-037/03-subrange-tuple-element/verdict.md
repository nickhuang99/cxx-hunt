# 03-subrange-tuple-element - std::tuple_element for std::ranges::subrange

**判定：支持**

- **feature**：std::tuple_element for std::ranges::subrange（P0896R4）
- **page**：cppreference `en/cpp/ranges/subrange/tuple_element.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/subrange/tuple_element.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4439a7a296ee | `1 1\n` |
| clang | 0 | 0 | 4439a7a296ee | `1 1\n` |
| ftlc | 0 | 0 | 4439a7a296ee | `1 1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
