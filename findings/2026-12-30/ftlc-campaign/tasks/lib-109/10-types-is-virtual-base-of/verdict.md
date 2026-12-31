# lib-109/10-types-is-virtual-base-of — std::is_virtual_base_of

**判定：DIFF**

- **feature**：std::is_virtual_base_of（P2985R0 (C++26)）
- **page**：cppreference `en/cpp/types/is virtual base of.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is virtual base of.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| clang | 0 | 0 | fa1c53cfad89 | `1 0\n` |
| ftlc | 1 | - | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/10-types-is-virtual-base-of/case.cpp:4:41: error: use of undeclared identifier 'is_virtual_base_of_v'`
- **三方同输出**：false
- **备注**：known 家族 #1353（GitHub 查重命中，不重提）; gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-109/10-types-is-virtual-base-of/case.cpp:4:41: error: use of undeclared identifier 'is_virtual_base_of_v'
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
