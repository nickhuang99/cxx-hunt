# 19-inout-ptr-t-ptr - std::inout_ptr_t::inout_ptr (construct)

**判定：支持**

- **feature**：std::inout_ptr_t::inout_ptr (construct)（P1132R8）
- **page**：cppreference `en/cpp/memory/inout_ptr_t/inout_ptr.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout_ptr_t/inout_ptr.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 56ddc5039592 | `ok 9\n` |
| clang | 0 | 0 | 56ddc5039592 | `ok 9\n` |
| ftlc | 0 | 0 | 56ddc5039592 | `ok 9\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
