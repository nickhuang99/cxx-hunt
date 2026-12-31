# lib-102/01-chrono-leap-second-operator-cmp — std::chrono::leap_second comparison operators

**判定：拒绝**

- **feature**：std::chrono::leap_second comparison operators（P2592R3）
- **page**：cppreference `en/cpp/chrono/leap second/operator cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap second/operator cmp.html`（镜像缺该页）
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 1 | - | - | `` |
- gcc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/01-chrono-leap-second-operator-cmp/case.cpp:4:19: error: 'leap_seconds' was not declared in this scope`
- clang error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/01-chrono-leap-second-operator-cmp/case.cpp:4:19: error: use of undeclared identifier 'leap_seconds'; did you mean 'leap_second'?`
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/01-chrono-leap-second-operator-cmp/case.cpp:4:19: error: use of undeclared identifier 'leap_seconds'`
- **三方同输出**：false
- **备注**：三方均拒 gcc=1 clang=1 ftlc=1 ; gcc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/01-chrono-leap-second-operator-cmp/case.cpp:4:19: error: 'leap_seconds' was not declared in this scope | ftlc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-102/01-chrono-leap-second-operator-cmp/case.cpp:4:19: error: use of undeclared identifier 'leap_seconds'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
