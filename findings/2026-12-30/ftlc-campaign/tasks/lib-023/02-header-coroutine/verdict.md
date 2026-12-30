# 02-header-coroutine - header/coroutine

**判定：支持**

- **feature**：header/coroutine（P0912R5 / P1135R6）
- **page**：cppreference `en/cpp/header/coroutine.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/coroutine.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 4d5e5cb02377 | `cnt=3 sum=30 done=1 noop=1 empty=1\nsa=0 sn=1\ntmpl=0\n` |
| clang | 0 | 0 | 4d5e5cb02377 | `cnt=3 sum=30 done=1 noop=1 empty=1\nsa=0 sn=1\ntmpl=0\n` |
| ftlc | 0 | 0 | 4d5e5cb02377 | `cnt=3 sum=30 done=1 noop=1 empty=1\nsa=0 sn=1\ntmpl=0\n` |
- **三方同输出**：true
- **备注**：<coroutine>: promise_type/co_yield/co_return round trip, coroutine_handle from_promise/done/resume/destroy, noop_coroutine, coroutine_traits, suspend_always/suspend_never await_ready.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
