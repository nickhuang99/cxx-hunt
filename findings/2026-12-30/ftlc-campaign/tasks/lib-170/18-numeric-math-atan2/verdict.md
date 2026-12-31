# 18-numeric-math-atan2 — std::atan2, std::atan2f, std::atan2l

- **Feature**: std::atan2, std::atan2f, std::atan2l
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/atan2.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=dd37f56b905db504f502274619288965 ; clang run=0 md5=dd37f56b905db504f502274619288965 ; ftlc run=0 md5=dd37f56b905db504f502274619288965
  - gcc out: `'q1=0.463647609001 q2=2.677945044589\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=q1=0.463647609001 q2=2.677945044589
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
