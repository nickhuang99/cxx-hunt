# 11-header — Standard library headers (Metaprogramming view)

- **Feature**: Standard library headers (Metaprogramming view)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header.html`
- **规范**: N3337 17.6.1
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=0 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc run=0 md5=5b90afae03cfe867283104969d4e1f92 ; clang run=None md5=None ; ftlc run=0 md5=5b90afae03cfe867283104969d4e1f92
  - gcc out: `'1101\n'`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: header page (Metaprogramming view): <type_traits> header usable
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
