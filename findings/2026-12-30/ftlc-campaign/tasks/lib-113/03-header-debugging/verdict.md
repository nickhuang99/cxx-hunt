# 03-header-debugging - Standard library header <debugging>

**判定：拒绝**

- **feature**：Standard library header <debugging>（P2546R5 (C++26)）
- **page**：cppreference `en/cpp/header/debugging.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/debugging.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | None | - | `` |
| clang | 1 | None | - | `` |
| ftlc | 1 | None | - | `` |
- gcc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-113/03-header-debugging/case.cpp:7:50: error: 'is_debugger_present' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-113/03-header-debugging/case.cpp:7:50: error: no member named 'is_debugger_present' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2cb71-7ebf-7b7d-bb51-cef0ff7c8d4b/findings/2026-12-30/ftlc-campaign/tasks/lib-113/03-header-debugging/case.cpp:7:45: error: use of undeclared identifier 'is_debugger_present'`
- **三方同输出**：true
- **环境**：ftlc 0.5.9 (x64-linux official) / gcc (GCC) 16.2.0 / clang 22.1.8 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp/ftlc-lib-lib-113-pz0j6poc。
