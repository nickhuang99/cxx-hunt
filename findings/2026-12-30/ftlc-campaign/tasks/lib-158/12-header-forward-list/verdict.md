# 12-header-forward-list — <forward_list>

- **Feature**: <forward_list>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/forward list.html`
- **规范**: N3337 23.3.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=99 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc err: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', 'lib-158/12-header-forward-list/case.cpp', '-o', '/tmp/ftlc-worker-r93irhoo/12_gcc.out', '-lm']' timed out after 299.999`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: forward_list header: push_front/begin/end/front
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
