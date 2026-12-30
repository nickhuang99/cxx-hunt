# 09-header-debugging - <debugging> header

**判定：拒绝**

- **feature**：<debugging> header（P2546R5）
- **page**：cppreference `en/cpp/header/debugging.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/debugging.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c6a1-68f2-791d-a3f0-44de312ff570/findings/2026-12-30/ftlc-campaign/tasks/lib-015/09-header-debugging/case.cpp:3:18: error: 'is_debugger_present' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2c6a1-68f2-791d-a3f0-44de312ff570/findings/2026-12-30/ftlc-campaign/tasks/lib-015/09-header-debugging/case.cpp:3:18: error: no member named 'is_debugger_present' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2c6a1-68f2-791d-a3f0-44de312ff570/findings/2026-12-30/ftlc-campaign/tasks/lib-015/09-header-debugging/case.cpp:3:13: error: use of undeclared identifier 'is_debugger_present'`
- **三方同输出**：true
- **备注**：<debugging> 是 C++26 内容（P2546R5），在 -std=c++23 下三方一致拒绝（同 lib-002/18）
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
