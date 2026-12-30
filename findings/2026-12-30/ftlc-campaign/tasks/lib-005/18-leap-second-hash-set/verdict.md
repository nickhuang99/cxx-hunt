# 18-leap-second-hash-set - std::hash<std::chrono::leap_second> (in set)

**判定：拒绝**

- **feature**：std::hash<std::chrono::leap_second> (in set)（P2592R3）
- **page**：cppreference `en/cpp/chrono/leap_second/hash.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap_second/hash.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/18-leap-second-hash-set/case.cpp:6:25: error: 'leap_seconds' was not declared in this scope`
- clang error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/18-leap-second-hash-set/case.cpp:6:25: error: use of undeclared identifier 'leap_seconds'; did you mean 'leap_second'?`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-005/18-leap-second-hash-set/case.cpp:5:22: error: FTLC does not support a time-zone database (time zones other than UTC)`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
