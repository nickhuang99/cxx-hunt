# 05-numeric-complex-acos — std::acos(std::complex)

- **Feature**: std::acos(std::complex)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/acos.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=0fdcad08ce1a6d3601806d779184a01b ; clang run=0 md5=0fdcad08ce1a6d3601806d779184a01b ; ftlc run=0 md5=0fdcad08ce1a6d3601806d779184a01b
  - gcc out: `'re=1.069187473519 im=-0.281396056245\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=re=1.069187473519 im=-0.281396056245
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-j3kutthj
