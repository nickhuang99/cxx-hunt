# 05-inout-ptr-t-ctor - std::inout_ptr_t<Smart,Pointer,Args...>::inout_ptr_t

**判定：支持**

- **feature**：std::inout_ptr_t<Smart,Pointer,Args...>::inout_ptr_t（P1132R8 (C++23)）
- **page**：cppreference `en/cpp/memory/inout ptr t/inout ptr t.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout ptr t/inout ptr t.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 6d7fce9fee47 | `3\n` |
| clang | 0 | 0 | 6d7fce9fee47 | `3\n` |
| ftlc | 0 | 0 | 6d7fce9fee47 | `3\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-116-8wrtvyoc。
