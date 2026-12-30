# 08-allocator-traits-allocate - std::allocator_traits<Alloc>::allocate

**判定：支持**

- **feature**：std::allocator_traits<Alloc>::allocate（N/A (C++11, constexpr since C++20)）
- **page**：cppreference `en/cpp/memory/allocator_traits/allocate.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator_traits/allocate.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | af1eab448212 | `9 4\n1\n` |
| clang | 0 | 0 | af1eab448212 | `9 4\n1\n` |
| ftlc | 0 | 0 | af1eab448212 | `9 4\n1\n` |
- **三方同输出**：true
- **备注**：allocate(a, n) forwards to a.allocate(n); deallocate(a, p, n) forwards to a.deallocate(p, n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
