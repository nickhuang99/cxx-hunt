# 01-numeric-fenv-fe-exceptions — FE_DIVBYZERO / FE_INEXACT / FE_INVALID / FE_OVERFLOW / FE_UNDERFLOW / FE_ALL_EXCEPT

- **Feature**: FE_DIVBYZERO / FE_INEXACT / FE_INVALID / FE_OVERFLOW / FE_UNDERFLOW / FE_ALL_EXCEPT
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/fenv/FE_exceptions.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4c6d9d8fb92b22ef17c0f25b14b0e75d ; clang run=0 md5=4c6d9d8fb92b22ef17c0f25b14b0e75d ; ftlc run=0 md5=4c6d9d8fb92b22ef17c0f25b14b0e75d
  - gcc out: `'got=1 clear=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=got=1 clear=1
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
