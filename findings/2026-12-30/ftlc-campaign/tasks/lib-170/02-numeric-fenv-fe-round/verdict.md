# 02-numeric-fenv-fe-round — FE_DOWNWARD / FE_TONEAREST / FE_TOWARDZERO / FE_UPWARD

- **Feature**: FE_DOWNWARD / FE_TONEAREST / FE_TOWARDZERO / FE_UPWARD
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/fenv/FE_round.html`
- **规范**: C++11 (N3337)
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=05a0e8f65c56159c64a0da93b5ea5fcd ; clang run=0 md5=05a0e8f65c56159c64a0da93b5ea5fcd ; ftlc run=0 md5=05a0e8f65c56159c64a0da93b5ea5fcd
  - gcc out: `'up=1 down=1 default_nearest=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: wave-4 re-run (was not_run): three-way cc=0 run=0 md5 identical; out=up=1 down=1 default_nearest=1
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-w4-h6zbnnr2
