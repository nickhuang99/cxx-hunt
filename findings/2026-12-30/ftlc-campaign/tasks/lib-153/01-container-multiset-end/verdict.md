# 01-container-multiset-end — std::multiset<int>::end / cnd

- **Feature**: std::multiset<int>::end / cnd
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/end.html`
- **规范**: N3337 23
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=0d23248542d702d311e9c8ef91340a00 ; clang run=0 md5=0d23248542d702d311e9c8ef91340a00 ; ftlc run=0 md5=0d23248542d702d311e9c8ef91340a00
  - gcc out: `'n=3 last=3 ceq=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: multiset end/cnd iterators (non-empty container)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-8ylmxvm9
