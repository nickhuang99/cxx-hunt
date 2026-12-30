# 03-inout-ptr-t-operator-ptr - std::inout_ptr_t::operator Pointer* / operator void**

**判定：支持**

- **feature**：std::inout_ptr_t::operator Pointer* / operator void**（P1132R8）
- **page**：cppreference `en/cpp/memory/inout_ptr_t/operator_ptr.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout_ptr_t/operator_ptr.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4e85cb8280f9 | `8 11\n4\n` |
| clang | 0 | 0 | 4e85cb8280f9 | `8 11\n4\n` |
| ftlc | 0 | 0 | 4e85cb8280f9 | `8 11\n4\n` |
- **三方同输出**：true
- **备注**：exposes address of stored Pointer (1) or void* (2); (2) disabled when Pointer is void*
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
