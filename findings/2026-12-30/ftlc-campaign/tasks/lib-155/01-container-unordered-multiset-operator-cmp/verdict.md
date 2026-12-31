# 01-container-unordered-multiset-operator-cmp — operator== != (unordered_multiset)

- **Feature**: operator== != (unordered_multiset)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered multiset/operator cmp.html`
- **规范**: N3337 23.5
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c ; clang run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c ; ftlc run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c
  - gcc out: `'1 1 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: unordered_multiset operator== / != (order-independent equality)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-6uml9h5w
