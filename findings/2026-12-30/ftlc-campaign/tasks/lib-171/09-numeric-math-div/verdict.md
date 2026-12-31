# 09-numeric-math-div — std::div, std::ldiv, std::lldiv, std::imaxdiv

- **Feature**: std::div, std::ldiv, std::lldiv, std::imaxdiv
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/div.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4f6934fddaf65529ed99a97c805af41f ; clang run=0 md5=4f6934fddaf65529ed99a97c805af41f ; ftlc run=0 md5=4f6934fddaf65529ed99a97c805af41f
  - gcc out: `'d=3/2 l=3/2 ll=3/2\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=d=3/2 l=3/2 ll=3/2
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-5_x_bmfv
