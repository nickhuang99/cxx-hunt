# 12-header-latch - header/latch

**判定：支持**

- **feature**：header/latch（P1135R6）
- **page**：cppreference `en/cpp/header/latch.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/latch.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 840614c34747 | `before=0 mid=0\nafter=1\naa=1\nzero=1\nop=1\n` |
| clang | 0 | 0 | 840614c34747 | `before=0 mid=0\nafter=1\naa=1\nzero=1\nop=1\n` |
| ftlc | 0 | 0 | 840614c34747 | `before=0 mid=0\nafter=1\naa=1\nzero=1\nop=1\n` |
- **三方同输出**：true
- **备注**：<latch>: count_down(n)/try_wait/wait, arrive_and_wait with a thread, latch(0) is already open. NOTE: latch.max() is PTRDIFF_MAX in gcc/clang (INT_MAX) — not asserted as exact value.
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
