# lib-101/04-atomic-atomic-fetch-min — std::atomic_fetch_min / atomic_fetch_min_explicit

**判定：DIFF**

- **feature**：std::atomic_fetch_min / atomic_fetch_min_explicit（P0493R5）
- **page**：cppreference `en/cpp/atomic/atomic fetch min.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic fetch min.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | f248b7132d68 | `5 2 1\n` |
| clang | 0 | 0 | f248b7132d68 | `5 2 1\n` |
| ftlc | 1 | - | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-101/04-atomic-atomic-fetch-min/case.cpp:4:11: error: use of undeclared identifier 'atomic_fetch_min'`
- **三方同输出**：false
- **备注**：known family candidate: #1622 ; gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-101/04-atomic-atomic-fetch-min/case.cpp:4:11: error: use of undeclared identifier 'atomic_fetch_min'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
