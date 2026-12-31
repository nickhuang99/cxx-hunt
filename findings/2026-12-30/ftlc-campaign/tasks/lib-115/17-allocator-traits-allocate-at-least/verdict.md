# 17-allocator-traits-allocate-at-least - std::allocator_traits<Alloc>::allocate_at_least

**判定：支持**

- **feature**：std::allocator_traits<Alloc>::allocate_at_least（P0401R6 (C++23)）
- **page**：cppreference `en/cpp/memory/allocator traits/allocate at least.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator traits/allocate at least.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b75cbbdbf799 | `1 4\n` |
| clang | 0 | 0 | b75cbbdbf799 | `1 4\n` |
| ftlc | 0 | 0 | b75cbbdbf799 | `1 4\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-115-d2n74h52。
