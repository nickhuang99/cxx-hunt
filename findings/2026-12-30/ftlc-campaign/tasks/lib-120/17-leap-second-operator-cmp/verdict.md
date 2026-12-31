# 17-leap-second-operator-cmp - operator==,<,<=,>,>=,<=>(leap_second)

**判定：ftlc-unsupported**

- **feature**：operator==,<,<=,>,>=,<=>(leap_second)（P2674R1 / P1614R2 (C++20)）
- **page**：cppreference `en/cpp/chrono/leap second/operator cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap second/operator cmp.html`
- **标准**：-std=c++20 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 1830c4e23634 | `1 1 1 1\n` |
| clang | 0 | 0 | 1830c4e23634 | `1 1 1 1\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-af76-7301-80f7-88d4a6099b27/findings/2026-12-30/ftlc-campaign/tasks/lib-120/17-leap-second-operator-cmp/case.cpp:4:20: error: FTLC does not support a time-zone database (time zones other than UTC)`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-120-f_gc573d。
