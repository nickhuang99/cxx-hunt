# 12-container-vector-emplace — vector::emplace

- **Feature**: vector::emplace
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/emplace.html`
- **规范**: N3337 23.3.6
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=5a289a9caf8ad43a5a694f5889095a2b ; clang run=0 md5=5a289a9caf8ad43a5a694f5889095a2b ; ftlc run=0 md5=5a289a9caf8ad43a5a694f5889095a2b
  - gcc out: `'1 2 3 2 3\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: vector::emplace returns iterator to new element
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-6uml9h5w
