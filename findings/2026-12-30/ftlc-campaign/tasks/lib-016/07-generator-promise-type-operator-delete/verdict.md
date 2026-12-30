# 07-generator-promise-type-operator-delete - std::generator<T>::promise_type::operator delete

**判定：支持**

- **feature**：std::generator<T>::promise_type::operator delete（P2502R2/P2787R0）
- **page**：cppreference `en/cpp/coroutine/generator/promise_type/operator_delete.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/generator/promise_type/operator_delete.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f0dafd74ee00 | `7 1 1\n` |
| clang | 0 | 0 | f0dafd74ee00 | `7 1 1\n` |
| ftlc | 0 | 0 | f0dafd74ee00 | `7 1 1\n` |
- **三方同输出**：true
- **备注**：deallocates coroutine state memory using allocator equal to the one used by operator new; counting allocator observes the allocate/deallocate pair
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
