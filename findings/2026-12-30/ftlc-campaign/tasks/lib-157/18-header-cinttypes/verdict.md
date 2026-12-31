# 18-header-cinttypes — <cinttypes>

- **Feature**: <cinttypes>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/cinttypes.html`
- **规范**: N3337 27.9.3
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=0 / clang cc=99 / ftlc cc=0 ; run_same=n/a
  - gcc run=0 md5=ac9e0dd82478448a8c28459244b371fc ; clang run=None md5=None ; ftlc run=0 md5=ac9e0dd82478448a8c28459244b371fc
  - gcc out: `'42 1\n'`
  - clang err: `SPAWN-ERROR: Command '['/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++', '-std=c++11', '-O0', '-nostdinc++', '-isystem', '/mnt/sda1/gccdev/install/include/c++/16.2.0', '-isystem', '/mnt/sda1/gccd`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: cinttypes header: PRId64 macro formatting + INT64_MAX
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
