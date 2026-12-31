# lib-166/11-memory-owner-equal — std::owner_equal (C++26)

**判定：拒绝**

- **feature**：std::owner_equal (C++26)（C++11 (N3337)）
- **page**：cppreference `en/cpp/memory/owner equal.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/owner equal.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 1 | - | - | `` |
- gcc error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/11-memory-owner-equal/case.cpp:4:10: error: 'owner_equal' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/11-memory-owner-equal/case.cpp:4:10: error: no type named 'owner_equal' in namespace 'std'`
- ftlc error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/11-memory-owner-equal/case.cpp:4:5: error: use of undeclared identifier 'owner_equal'`
- **三方同输出**：false
- **备注**：三方均拒 gcc=1 clang=1 ftlc=1 ; gcc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/11-memory-owner-equal/case.cpp:4:10: error: 'owner_equal' is not a member of 'std' | ftlc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-166/11-memory-owner-equal/case.cpp:4:5: error: use of undeclared identifier 'owner_equal'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
