# lib-111/13-container-multimap-multimap — std::multimap::multimap (constructor, from_range C++23)

**判定：DIFF**

- **feature**：std::multimap::multimap (constructor, from_range C++23)（P1206R7）
- **page**：cppreference `en/cpp/container/multimap/multimap.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/multimap.html`
- **标准**：-std=c++23 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | b0dd568290fd | `3 2 2 3\n` |
| clang | 0 | 0 | b0dd568290fd | `3 2 2 3\n` |
| ftlc | 1 | - | - | `` |
- ftlc error: `/home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-111/13-container-multimap-multimap/case.cpp:10:27: error: no matching constructor for call to 'std::multimap<int, int>(const std::from_ran`
- **三方同输出**：false
- **备注**：known 家族 #1633（GitHub 查重命中，不重提）; gcc/clang 接受 ftlc 拒: /home/nick/workspace/01a2cbce-a31a-7b02-816d-12f5f523ccf6/findings/2026-12-30/ftlc-campaign/tasks/lib-111/13-container-multimap-multimap/case.cpp:10:27: error: no matching constructor for call to 'std::multimap<int, int>(const std::from_ran
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）；clang 列 = clang 23.1.7（brief 所写路径 22.1.8 在 -std=c++26 下 assert 崩溃）
