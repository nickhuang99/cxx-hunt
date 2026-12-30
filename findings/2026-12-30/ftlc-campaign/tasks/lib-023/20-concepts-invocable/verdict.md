# 20-concepts-invocable - concepts/invocable

**判定：支持**

- **feature**：concepts/invocable（P0898R3）
- **page**：cppreference `en/cpp/concepts/invocable.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/concepts/invocable.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0759b0f406db | `inv=1 0 0\ninv_fn=1 1\nnothrow=0\nnothrow_r=0\ninv_fp=1\nordinary=1\nlam=1 0\n` |
| clang | 0 | 0 | 0759b0f406db | `inv=1 0 0\ninv_fn=1 1\nnothrow=0\nnothrow_r=0\ninv_fp=1\nordinary=1\nlam=1 0\n` |
| ftlc | 0 | 0 | 0759b0f406db | `inv=1 0 0\ninv_fn=1 1\nnothrow=0\nnothrow_r=0\ninv_fp=1\nordinary=1\nlam=1 0\n` |
- **三方同输出**：true
- **备注**：invocable: function object arity, function pointer &freefn, function type int(*(int)), callable-as-void-returning (invocable_r removed in C++20), is_nothrow_invocable, lambda arity, non-callable rejected.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
