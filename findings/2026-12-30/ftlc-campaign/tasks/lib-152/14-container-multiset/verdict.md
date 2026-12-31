# 14-container-multiset — Containers library (Iterators view: multiset)

- **Feature**: Containers library (Iterators view: multiset)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset.html`
- **规范**: N3337 23
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=1c26e8cbcc28fa7097ec7743a37ea4c8 ; clang run=0 md5=1c26e8cbcc28fa7097ec7743a37ea4c8 ; ftlc run=0 md5=1c26e8cbcc28fa7097ec7743a37ea4c8
  - gcc out: `'nonempty=1 cbegin_eq=1 v=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: container page (Iterators view): multiset begin/cbegin
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-or99pxb5
