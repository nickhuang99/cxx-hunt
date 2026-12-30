# 13-header-semaphore - header/semaphore

**判定：支持**

- **feature**：header/semaphore（P1135R6）
- **page**：cppreference `en/cpp/header/semaphore.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/semaphore.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 2fb31730f995 | `max=10 cur=2\nfor=1\nuntil=1\nbin=0 maxt=1\ndrain=0\n` |
| clang | 0 | 0 | 2fb31730f995 | `max=10 cur=2\nfor=1\nuntil=1\nbin=0 maxt=1\ndrain=0\n` |
| ftlc | 0 | 0 | 2fb31730f995 | `max=10 cur=2\nfor=1\nuntil=1\nbin=0 maxt=1\ndrain=0\n` |
- **三方同输出**：true
- **备注**：<semaphore>: counting_semaphore<10>(2) max()==10, try_acquire, release(n), try_acquire_for/until, binary_semaphore release from thread + acquire, static_assert max().
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
