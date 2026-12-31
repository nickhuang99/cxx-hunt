# 07-header — Standard library headers (Containers view)

- **Feature**: Standard library headers (Containers view)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header.html`
- **规范**: N3337 17.6.1
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=882abc83f4a811d0b15221fec07435c4 ; clang run=0 md5=882abc83f4a811d0b15221fec07435c4 ; ftlc run=0 md5=882abc83f4a811d0b15221fec07435c4
  - gcc out: `'3 1 3\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: header page (Containers view): <array> header usable
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
