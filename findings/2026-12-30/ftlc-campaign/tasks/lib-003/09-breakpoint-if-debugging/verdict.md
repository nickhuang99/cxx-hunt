# 09-breakpoint-if-debugging - std::breakpoint_if_debugging

**判定：拒绝**

- **feature**：std::breakpoint_if_debugging（P2546R5）
- **page**：cppreference `en/cpp/utility/breakpoint_if_debugging.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/breakpoint_if_debugging.html`
- **标准**：-std=c++26

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `collect2: error: ld returned 1 exit status`
- clang error: `clang-23: error: linker command failed with exit code 1 (use -v to see invocation)`
- ftlc error: `/home/nick/workspace/01a2c69f-8b12-795f-99a6-4662e4412a3c/findings/2026-12-30/ftlc-campaign/tasks/lib-003/09-breakpoint-if-debugging/case.cpp:3:13: error: use of undeclared identifier 'breakpoint_if_debugging'`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
