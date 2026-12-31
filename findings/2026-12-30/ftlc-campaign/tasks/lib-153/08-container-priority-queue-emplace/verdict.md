# 08-container-priority-queue-emplace — priority_queue::emplace

- **Feature**: priority_queue::emplace
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority queue/emplace.html`
- **规范**: N3337 23.6.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=2f363bc9f650f674a967b54f559917ff ; clang run=0 md5=2f363bc9f650f674a967b54f559917ff ; ftlc run=0 md5=2f363bc9f650f674a967b54f559917ff
  - gcc out: `'7 3\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: emplace pushes and preserves heap order
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-8ylmxvm9
