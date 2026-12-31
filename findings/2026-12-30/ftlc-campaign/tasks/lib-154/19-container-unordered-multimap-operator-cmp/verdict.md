# 19-container-unordered-multimap-operator-cmp — operator== != (unordered_multimap)

- **Feature**: operator== != (unordered_multimap)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered multimap/operator cmp.html`
- **规范**: N3337 23.5
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `lib-154/19-container-unordered-multimap-operator-cmp/case.cpp:4:32: error: wrong number of template arguments (1, should be at least 2)`
  - clang err: `lib-154/19-container-unordered-multimap-operator-cmp/case.cpp:4:10: error: too few template arguments for class template 'unordered_multimap'`
  - ftlc err: `lib-154/19-container-unordered-multimap-operator-cmp/case.cpp:4:34: error: too few template arguments for 'unordered_multimap'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: unordered_multimap operator== / != (order-independent equality)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-ij0w4rha
