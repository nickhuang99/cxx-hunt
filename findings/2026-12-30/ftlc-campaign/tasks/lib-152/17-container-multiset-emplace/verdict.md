# 17-container-multiset-emplace — multiset::emplace

- **Feature**: multiset::emplace
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multiset/emplace.html`
- **规范**: N3337 23.4.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=15c35fab6d05d432acc78c36726965f2 ; clang run=0 md5=15c35fab6d05d432acc78c36726965f2 ; ftlc run=0 md5=15c35fab6d05d432acc78c36726965f2
  - gcc out: `'3 2 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: multiset::emplace keeps duplicates
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-or99pxb5
