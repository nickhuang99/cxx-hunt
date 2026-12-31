# 20-container-list-emplace-back — list::emplace_back

- **Feature**: list::emplace_back
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/emplace back.html`
- **规范**: N3337 23.3.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=2d5d3e1c53b1e220a34057efe32c5699 ; clang run=0 md5=2d5d3e1c53b1e220a34057efe32c5699 ; ftlc run=0 md5=2d5d3e1c53b1e220a34057efe32c5699
  - gcc out: `'7 1 bb\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: list::emplace_back
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-wszv67t1
