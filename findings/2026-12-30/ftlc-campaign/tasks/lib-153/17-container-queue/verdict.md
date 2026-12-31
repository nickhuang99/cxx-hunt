# 17-container-queue — queue helper classes (uses_allocator)

- **Feature**: queue helper classes (uses_allocator)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/queue.html`
- **规范**: N3337 20.12.6
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; clang run=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; ftlc run=0 md5=b026324c6904b2a9cb4b88d6d61c81d1
  - gcc out: `'1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: queue page (Helper classes view): uses_allocator<queue<int>, allocator<int>>
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-8ylmxvm9
