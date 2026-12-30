# 01-inout-ptr-t-ctor - std::inout_ptr_t::inout_ptr_t (constructor)

**判定：支持**

- **feature**：std::inout_ptr_t::inout_ptr_t (constructor)（P1132R8）
- **page**：cppreference `en/cpp/memory/inout_ptr_t/inout_ptr_t.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout_ptr_t/inout_ptr_t.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | d2b131e8280a | `1\n1 21\n` |
| clang | 0 | 0 | d2b131e8280a | `1\n1 21\n` |
| ftlc | 0 | 0 | d2b131e8280a | `1\n1 21\n` |
- **三方同输出**：true
- **备注**：constructor adapts Smart& + captures args...; copy ctor explicitly deleted (neither copyable nor movable)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
