# 18-allocator-traits-allocate-at-least-dup - std::allocator_traits<Alloc>::allocate_at_least (dup page)

**判定：支持**

- **feature**：std::allocator_traits<Alloc>::allocate_at_least (dup page)（P0401R6 (C++23)）
- **page**：cppreference `en/cpp/memory/allocator traits/allocate at least.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator traits/allocate at least.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 401be239b8c9 | `5 1\n` |
| clang | 0 | 0 | 401be239b8c9 | `5 1\n` |
| ftlc | 0 | 0 | 401be239b8c9 | `5 1\n` |
- **三方同输出**：true
- **备注**：duplicate page within batch — aspect: allocate_at_least on vector flush / value check
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-115-d2n74h52。
