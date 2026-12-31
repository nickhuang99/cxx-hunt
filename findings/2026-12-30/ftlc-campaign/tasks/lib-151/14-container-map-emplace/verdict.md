# 14-container-map-emplace — map::emplace

- **Feature**: map::emplace
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/emplace.html`
- **规范**: N3337 23.4.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=0b2040496953495986aa7fde99ca0ffc ; clang run=0 md5=0b2040496953495986aa7fde99ca0ffc ; ftlc run=0 md5=0b2040496953495986aa7fde99ca0ffc
  - gcc out: `'1 0 10 10\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: map::emplace returns pair<iterator,bool>; duplicate key is not inserted
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-1useiynx
