# 01-utility-functional-boyer-moore-horspool-searcher - std::boyer_moore_horspool_searcher

**判定：DIFF**

- **feature**：std::boyer_moore_horspool_searcher（P0220R1）
- **page**：cppreference `en/cpp/utility/functional/boyer moore horspool searcher.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/boyer moore horspool searcher.html`
- **标准**：-std=c++17

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | -1 | None | - | `` |
| clang | -1 | None | - | `` |
| ftlc | 0 | 0 | 6bcf89c31983 | `pos=6\n` |
- gcc error: `Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++17', '-O0', '/home/nick/workspace/01a2cb71-928a-7a3c-87a6-02480b834b9e/findings/2026-12-30/ftlc-campaign/tasks/lib-144/01-utility-functional-boyer-moore-horspool-searcher/case.cpp', '-o`
- clang error: `Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++17', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu', '`
- **三方同输出**：false
- **环境**：ftlc 0.5.9 (x64-linux) / gcc (GCC) 16.2.0 / clang (brief: 23.1.8; binary reports 22.1.8) / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
