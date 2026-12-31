# 15-header-ccomplex — <ccomplex>

- **Feature**: <ccomplex>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/ccomplex.html`
- **规范**: C++11 26.8.2 (deprecated in C++17, removed in C++20? no: removed in C++17? see header page)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=99 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc err: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', 'lib-157/15-header-ccomplex/case.cpp', '-o', '/tmp/ftlc-worker-7fjmsy1g/15_gcc.out', '-lm']' timed out after 299.9999718`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: ccomplex header exists (deprecated in C++17; still a header in compilers)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
