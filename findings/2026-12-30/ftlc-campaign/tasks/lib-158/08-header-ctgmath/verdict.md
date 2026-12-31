# 08-header-ctgmath — <ctgmath>

- **Feature**: <ctgmath>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/ctgmath.html`
- **规范**: N3337 26.8.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=0 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; clang run=None md5=None ; ftlc run=0 md5=4439a7a296ee24e78e402d0cd534fa27
  - gcc out: `'1 1\n'`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: ctgmath header: sin/cos from C++11 complex overloads
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
