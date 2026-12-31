# lib-165/11-memory-allocation-result — std::allocation_result (C++23)

**判定：DIFF**

- **feature**：std::allocation_result (C++23)（C++11 (N3337)）
- **page**：cppreference `en/cpp/memory/allocation result.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/allocation result.html`
- **标准**：-std=c++11 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 1 | - | - | `` |
| clang | 1 | - | - | `` |
| ftlc | 0 | 0 | e8ad23f22862 | `count=3\n` |
- gcc error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: 'allocation_result' is not a member of 'std'`
- clang error: `/home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: no member named 'allocation_result' in namespace 'std'`
- **三方同输出**：false
- **备注**：gcc/clang 拒 ftlc 接受: gcc=1 clang=1 ftlc=0 ; gcc: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: 'allocation_result' is not a member of 'std' | clang: /home/nick/workspace/01a2cbff-05dc-7d97-8035-071cb31668b7/findings/2026-12-30/ftlc-campaign/tasks/lib-165/11-memory-allocation-result/case.cpp:4:10: error: no member named 'allocation_result' in namespace 'std'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
