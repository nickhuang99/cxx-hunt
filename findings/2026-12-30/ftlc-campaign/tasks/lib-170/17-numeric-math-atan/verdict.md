# 17-numeric-math-atan — std::atan

- **Feature**: std::atan
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/atan.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=bb3d94795a13407435e437131e851307 ; clang run=0 md5=bb3d94795a13407435e437131e851307 ; ftlc run=0 md5=bb3d94795a13407435e437131e851307
  - gcc out: `'atan=0.463647609001\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=atan=0.463647609001
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
