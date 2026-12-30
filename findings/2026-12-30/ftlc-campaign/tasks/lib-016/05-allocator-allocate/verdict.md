# 05-allocator-allocate - std::allocator<T>::allocate

**判定：支持**

- **feature**：std::allocator<T>::allocate（N/A (C++17/20 form; C++23 constexpr)）
- **page**：cppreference `en/cpp/memory/allocator/allocate.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator/allocate.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | a6b3179c9443 | `1 5\n4.0\n` |
| clang | 0 | 0 | a6b3179c9443 | `1 5\n4.0\n` |
| ftlc | 0 | 0 | a6b3179c9443 | `1 5\n4.0\n` |
- **三方同输出**：true
- **备注**：allocate(n) returns T* (since C++20), starts array lifetime; deallocate(p, n) releases
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
