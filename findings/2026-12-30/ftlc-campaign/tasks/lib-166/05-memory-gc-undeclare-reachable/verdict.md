# lib-166/05-memory-gc-undeclare-reachable — std::undeclare_reachable

**判定：DIFF**

- **feature**：std::undeclare_reachable（C++11 (N3337)）
- **page**：cppreference `en/cpp/memory/gc/undeclare reachable.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/undeclare reachable.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 5d5a2bac2daf | `same=1\n` |
| clang | 0 | 0 | 5d5a2bac2daf | `same=1\n` |
| ftlc | 1 | - | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/05-memory-gc-undeclare-reachable/case.cpp:5:5: error: use of undeclared identifier 'declare_reachable'`
- **三方同输出**：false
- **备注**：gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/05-memory-gc-undeclare-reachable/case.cpp:5:5: error: use of undeclared identifier 'declare_reachable'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
