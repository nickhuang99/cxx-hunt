# 03-numeric-fenv-feclearexcept — std::feclearexcept

- **Feature**: std::feclearexcept
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/fenv/feclearexcept.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=2f01aad62ec56ba0bc3a6fdef33c3eee ; clang run=0 md5=2f01aad62ec56ba0bc3a6fdef33c3eee ; ftlc run=0 md5=2f01aad62ec56ba0bc3a6fdef33c3eee
  - gcc out: `'rc=0 before=1 after=0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=rc=0 before=1 after=0
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
