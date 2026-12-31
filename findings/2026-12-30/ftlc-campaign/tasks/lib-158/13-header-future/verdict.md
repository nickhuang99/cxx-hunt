# 13-header-future — <future>

- **Feature**: <future>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/future.html`
- **规范**: N3337 30.6
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=99 / clang cc=99 / ftlc cc=99 ; run_same=n/a
  - gcc err: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', 'lib-158/13-header-future/case.cpp', '-o', '/tmp/ftlc-worker-r93irhoo/13_gcc.out', '-lm']' timed out after 299.999966925`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
  - ftlc err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux', '-std=c++11', '-O0', 'lib-158/13-header-future/case.cpp', '-o', '/tmp/ftlc-worker-r93irhoo/13_ftlc.out']' timed out afte`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: future header: promise/future get/valid
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
