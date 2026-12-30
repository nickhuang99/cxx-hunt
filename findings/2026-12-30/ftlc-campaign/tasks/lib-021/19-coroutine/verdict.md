# 19-coroutine - <coroutine>: coroutine_handle / suspend_always / suspend_never / coroutine_traits / noop_coroutine

**判定：支持**

- **feature**：<coroutine>: coroutine_handle / suspend_always / suspend_never / coroutine_traits / noop_coroutine（P0912R5）
- **page**：cppreference `en/cpp/coroutine.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/coroutine.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 9350e1b16ea3 | `3 0 1 1\n` |
| clang | 0 | 0 | 9350e1b16ea3 | `3 0 1 1\n` |
| ftlc | 0 | 0 | 9350e1b16ea3 | `3 0 1 1\n` |
- **三方同输出**：true
- **备注**：minimal generator with promise_type: co_yield 1; co_yield 2; handle resume/done/promise; coroutine_traits; noop_coroutine resume
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
