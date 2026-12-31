# 18-header-memory-resource — <memory_resource>

- **Feature**: <memory_resource>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory resource.html`
- **规范**: P0220R1 (C++17)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `lib-158/18-header-memory-resource/case.cpp:4:10: error: 'std::pmr' has not been declared`
  - clang err: `lib-158/18-header-memory-resource/case.cpp:4:10: error: no member named 'pmr' in namespace 'std'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: memory_resource header under -std=c++11: ftlc exposes std::pmr, gcc/clang do not
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
