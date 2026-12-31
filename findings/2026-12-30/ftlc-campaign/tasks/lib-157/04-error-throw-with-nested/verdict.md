# 04-error-throw-with-nested — std::throw_with_nested

- **Feature**: std::throw_with_nested
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/throw with nested.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3ce32d6103b9c9f31844f94bccd08ce2 ; clang run=0 md5=3ce32d6103b9c9f31844f94bccd08ce2 ; ftlc run=0 md5=3ce32d6103b9c9f31844f94bccd08ce2
  - gcc out: `'outer=1 inner=5\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: throw_with_nested wraps current exception into the thrown object
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
