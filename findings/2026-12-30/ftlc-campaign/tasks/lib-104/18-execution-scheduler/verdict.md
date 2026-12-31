# lib-104/18-execution-scheduler — std::execution::scheduler concept

**判定：DIFF**

- **feature**：std::execution::scheduler concept（P2300R10）
- **page**：cppreference `en/cpp/execution/scheduler.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/execution/scheduler.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 0 | 0 | 890814c4442a | `never=0\n` |
- gcc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: 'scheduler' is not a member of 'std::execution'`
- clang error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: no member named 'scheduler' in namespace 'std::execution'`
- **三方同输出**：false
- **备注**：known family candidate: #1620 ; gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: 'scheduler' is not a member of 'std::execution' | clang: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-104/18-execution-scheduler/case.cpp:3:55: error: no member named 'scheduler' in namespace 'std::execution'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
