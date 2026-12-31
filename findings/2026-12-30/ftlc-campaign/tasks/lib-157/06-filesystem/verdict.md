# 06-filesystem — Filesystem library (C++17 under -std=c++11)

- **Feature**: Filesystem library (C++17 under -std=c++11)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/filesystem.html`
- **规范**: P0218R1 (C++17)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `lib-157/06-filesystem/case.cpp:4:10: error: 'std::filesystem' has not been declared`
  - clang err: `lib-157/06-filesystem/case.cpp:4:10: error: no member named 'filesystem' in namespace 'std'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: std::filesystem is exposed by ftlc under -std=c++11; gcc/clang reject it as C++17
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
