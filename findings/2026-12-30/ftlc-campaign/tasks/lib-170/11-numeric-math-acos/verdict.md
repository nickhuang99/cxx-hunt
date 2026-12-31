# 11-numeric-math-acos — std::acos

- **Feature**: std::acos
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/acos.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=c5c0ba0c982cd0f8f4d8a6b807d77874 ; clang run=0 md5=c5c0ba0c982cd0f8f4d8a6b807d77874 ; ftlc run=0 md5=c5c0ba0c982cd0f8f4d8a6b807d77874
  - gcc out: `'acos=1.047197551197\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=acos=1.047197551197
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
