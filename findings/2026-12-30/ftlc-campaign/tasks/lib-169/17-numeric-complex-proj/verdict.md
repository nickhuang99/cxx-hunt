# 17-numeric-complex-proj — std::proj(std::complex)

- **Feature**: std::proj(std::complex)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/complex/proj.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=029fab6d3a01d54b1bafeeac4fbc92c8 ; clang run=0 md5=029fab6d3a01d54b1bafeeac4fbc92c8 ; ftlc run=0 md5=029fab6d3a01d54b1bafeeac4fbc92c8
  - gcc out: `'re=1.000000000000 im=2.000000000000 inf_re=inf inf_im=0.000000000000\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=re=1.000000000000 im=2.000000000000 inf_re=inf inf_im=0.0000
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-j3kutthj
