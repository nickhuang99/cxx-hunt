# 04-container-multiset-rbegin — std::multiset<int>::rbegin / cbegin

- **Feature**: std::multiset<int>::rbegin / cbegin
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/rbegin.html`
- **规范**: N3337 23
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=9e3b6fe17c0ab0da871e42485c93c341 ; clang run=0 md5=9e3b6fe17c0ab0da871e42485c93c341 ; ftlc run=0 md5=9e3b6fe17c0ab0da871e42485c93c341
  - gcc out: `'r=3 same=1 nonend=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: multiset rbegin/cbegin iterators (non-empty container)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-8ylmxvm9
