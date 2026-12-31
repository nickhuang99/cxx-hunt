# 04-numeric-math-isgreaterequal — std::isgreaterequal

- **Feature**: std::isgreaterequal
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/isgreaterequal.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=32910b707cfa450bf140a780838fcc5e ; clang run=0 md5=32910b707cfa450bf140a780838fcc5e ; ftlc run=0 md5=32910b707cfa450bf140a780838fcc5e
  - gcc out: `'isgreaterequal_eq=1 nan=0 eq2=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=isgreaterequal_eq=1 nan=0 eq2=1
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-bb8cuvro
