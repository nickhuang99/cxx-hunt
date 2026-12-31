# 16-header-istream — <istream>

- **Feature**: <istream>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/istream.html`
- **规范**: N3337 27.7
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=99 / clang cc=99 / ftlc cc=99 ; run_same=n/a
  - gcc err: `SPAWN-ERROR: Command '['/mnt/sda1/gccdev/install/bin/g++', '-std=c++11', '-O0', 'lib-158/16-header-istream/case.cpp', '-o', '/tmp/ftlc-worker-r93irhoo/16_gcc.out', '-lm']' timed out after 299.99997312`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
  - ftlc err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux', '-std=c++11', '-O0', 'lib-158/16-header-istream/case.cpp', '-o', '/tmp/ftlc-worker-r93irhoo/16_ftlc.out']' timed out aft`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: istream header: istringstream >> int/string
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
