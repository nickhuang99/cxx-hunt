# 02-inout-ptr-t-dtor - std::inout_ptr_t::~inout_ptr_t (destructor)

**判定：支持**

- **feature**：std::inout_ptr_t::~inout_ptr_t (destructor)（P1132R8）
- **page**：cppreference `en/cpp/memory/inout_ptr_t/~inout_ptr_t.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/inout_ptr_t/~inout_ptr_t.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9505ad27625a | `1 42\n13\n55\n` |
| clang | 0 | 0 | 9505ad27625a | `1 42\n13\n55\n` |
| ftlc | 0 | 0 | 9505ad27625a | `1 42\n13\n55\n` |
- **三方同输出**：true
- **备注**：destructor stores the modified pointer back into the adapted smart pointer via release()+reset(ptr, args...)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
