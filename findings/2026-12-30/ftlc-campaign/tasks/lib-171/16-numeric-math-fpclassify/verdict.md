# 16-numeric-math-fpclassify — std::fpclassify

- **Feature**: std::fpclassify
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/fpclassify.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=f9d1ffd7c5a199e5796ef484db47b4af ; clang run=0 md5=f9d1ffd7c5a199e5796ef484db47b4af ; ftlc run=0 md5=f9d1ffd7c5a199e5796ef484db47b4af
  - gcc out: `'zero=1 normal=1 inf=1 nan=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=zero=1 normal=1 inf=1 nan=1
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-5_x_bmfv
