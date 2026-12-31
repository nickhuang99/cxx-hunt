# 14-header-atomic — <atomic>

- **Feature**: <atomic>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/atomic.html`
- **规范**: N3337 29.5
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=99 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc err: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', 'lib-157/14-header-atomic/case.cpp', '-o', '/tmp/ftlc-worker-7fjmsy1g/14_gcc.out', '-lm']' timed out after 299.999972126`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: atomic header: std::atomic<int> fetch_add/load/is_lock_free
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
