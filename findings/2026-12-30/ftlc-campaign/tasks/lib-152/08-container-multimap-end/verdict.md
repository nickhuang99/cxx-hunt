# 08-container-multimap-end — std::multimap<int,int>::end / cnd

- **Feature**: std::multimap<int,int>::end / cnd
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/end.html`
- **规范**: N3337 23
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=eb340983530d5c99b41db6877512d5c3 ; clang run=0 md5=eb340983530d5c99b41db6877512d5c3 ; ftlc run=0 md5=eb340983530d5c99b41db6877512d5c3
  - gcc out: `'n=3 last=2 ceq=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: multimap end/cnd iterators (non-empty container)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-or99pxb5
