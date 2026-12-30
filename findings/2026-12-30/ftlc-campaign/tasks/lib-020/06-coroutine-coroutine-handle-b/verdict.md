# 06-coroutine-coroutine-handle-b - std::coroutine_handle<void> + hash / operator== / operator<=>

**判定：支持**

- **feature**：std::coroutine_handle<void> + hash / operator== / operator<=>（P0912R5）
- **page**：cppreference `en/cpp/coroutine/coroutine_handle.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine/coroutine_handle.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 729a1827ca95 | `null_bool=0 eq_null=1 neq_null=1 hash_same=1 ordered=1\n` |
| clang | 0 | 0 | 729a1827ca95 | `null_bool=0 eq_null=1 neq_null=1 hash_same=1 ordered=1\n` |
| ftlc | 0 | 0 | 729a1827ca95 | `null_bool=0 eq_null=1 neq_null=1 hash_same=1 ordered=1\n` |
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
