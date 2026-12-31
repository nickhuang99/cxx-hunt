# 05-header-cstddef — <cstddef>

- **Feature**: <cstddef>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/cstddef.html`
- **规范**: N3337 18.2
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **DIFF**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `lib-158/05-header-cstddef/case.cpp:5:102: error: types may not be defined within '__builtin_offsetof'`
  - clang err: `lib-158/05-header-cstddef/case.cpp:5:100: error: 'S' cannot be defined in a type specifier`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: cstddef header: size_t/max_align_t/offsetof
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-r93irhoo
