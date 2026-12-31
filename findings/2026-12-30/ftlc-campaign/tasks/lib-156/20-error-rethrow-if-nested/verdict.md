# 20-error-rethrow-if-nested — std::rethrow_if_nested

- **Feature**: std::rethrow_if_nested
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/rethrow if nested.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=false
  - gcc run=-6 md5=d41d8cd98f00b204e9800998ecf8427e ; clang run=-6 md5=d41d8cd98f00b204e9800998ecf8427e ; ftlc run=TIMEOUT md5=None
  - gcc out: `''`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: rethrow_if_nested rethrows nested int, no-op when nested_ptr is null
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
