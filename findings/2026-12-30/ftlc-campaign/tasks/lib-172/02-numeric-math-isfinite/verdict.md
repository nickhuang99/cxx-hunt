# 02-numeric-math-isfinite — std::isfinite

- **Feature**: std::isfinite
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/isfinite.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=96f072a4454942c925fa56249be1c8e3 ; clang run=0 md5=96f072a4454942c925fa56249be1c8e3 ; ftlc run=0 md5=96f072a4454942c925fa56249be1c8e3
  - gcc out: `'one=1 inf=0 nan=0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=one=1 inf=0 nan=0
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-bb8cuvro
