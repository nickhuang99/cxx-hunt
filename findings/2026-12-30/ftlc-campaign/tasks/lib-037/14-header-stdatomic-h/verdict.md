# 14-header-stdatomic-h - <stdatomic.h> header

**判定：支持**

- **feature**：<stdatomic.h> header（N/A）
- **page**：cppreference `en/cpp/header/stdatomic.h.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/stdatomic.h.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 0 | 0 | 6d7fce9fee47 | `3\n` |
| ftlc | 0 | 0 | 6d7fce9fee47 | `3\n` |
- gcc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-037/14-header-stdatomic-h/case.cpp:3:13: error: 'atomic_int' was not declared in this scope`
- **三方同输出**：false
- **备注**：clang23 (own builtin <stdatomic.h>) + ftlc both cc=0 run=0 out=3; gcc16/libstdc++ 16 gates <stdatomic.h> on __cpp_lib_stdatomic_h (C++23 P0943R6) so it is empty under -std=c++20 - no ftlc defect (env/libstdc++ gate)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
