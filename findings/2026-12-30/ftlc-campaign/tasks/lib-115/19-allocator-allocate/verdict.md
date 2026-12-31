# 19-allocator-allocate - std::allocator<T>::allocate

**判定：支持**

- **feature**：std::allocator<T>::allocate（N3337 (C++11)）
- **page**：cppreference `en/cpp/memory/allocator/allocate.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocator/allocate.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 84bc3da1b3e3 | `7\n` |
| clang | 0 | 0 | 84bc3da1b3e3 | `7\n` |
| ftlc | 0 | 0 | 84bc3da1b3e3 | `7\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-115-d2n74h52。
