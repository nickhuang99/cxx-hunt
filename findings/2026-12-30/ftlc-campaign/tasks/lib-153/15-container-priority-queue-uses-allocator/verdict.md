# 15-container-priority-queue-uses-allocator — std::uses_allocator<std::priority_queue>

- **Feature**: std::uses_allocator<std::priority_queue>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/priority queue/uses allocator.html`
- **规范**: N3337 20.12.6
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=fa1c53cfad89089136b377113339ff82 ; clang run=0 md5=fa1c53cfad89089136b377113339ff82 ; ftlc run=0 md5=fa1c53cfad89089136b377113339ff82
  - gcc out: `'1 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: uses_allocator<priority_queue<int>, allocator<int>> is true; with int false
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-8ylmxvm9
