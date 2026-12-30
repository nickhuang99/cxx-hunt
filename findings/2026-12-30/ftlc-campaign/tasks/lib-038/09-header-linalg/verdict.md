# 09-header-linalg - <linalg> header (std::linalg)

**判定：拒绝**

- **feature**：<linalg> header (std::linalg)（P1673R13）
- **page**：cppreference `en/cpp/header/linalg.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/linalg.html`
- **标准**：-std=c++20

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-038/09-header-linalg/case.cpp:1:10: fatal error: linalg: No such file or directory`
- clang error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-038/09-header-linalg/case.cpp:1:10: fatal error: 'linalg' file not found`
- ftlc error: `/home/nick/workspace/01a2c6a1-64a8-75d2-a081-e8a6449cd367/findings/2026-12-30/ftlc-campaign/tasks/lib-038/09-header-linalg/case.cpp:1:2: error: 'linalg' file not found`
- **三方同输出**：true
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
