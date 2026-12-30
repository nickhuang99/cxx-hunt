# 11-header-barrier - header/barrier

**判定：支持**

- **feature**：header/barrier（P1135R6）
- **page**：cppreference `en/cpp/header/barrier.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/barrier.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | dfadfc5d3578 | `calls=2\nb2 done=1\nb4 ok\ndrop ok\ntrait=1\n` |
| clang | 0 | 0 | dfadfc5d3578 | `calls=2\nb2 done=1\nb4 ok\ndrop ok\ntrait=1\n` |
| ftlc | 0 | 0 | dfadfc5d3578 | `calls=2\nb2 done=1\nb4 ok\ndrop ok\ntrait=1\n` |
- **三方同输出**：true
- **备注**：<barrier>: completion function runs once per phase (2 phases, 3 threads), arrive_and_wait, arrive()+wait(token), arrive_and_drop (2-phase drop).
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
