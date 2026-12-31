# 02-chrono-duration-operator-arith4 — operator+,-,*,/,%(duration)

- **Feature**: operator+,-,*,/,%(duration)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/operator arith4.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3aaf8424530ee219ae3a11f5377a8e27 ; clang run=0 md5=3aaf8424530ee219ae3a11f5377a8e27 ; ftlc run=0 md5=3aaf8424530ee219ae3a11f5377a8e27
  - gcc out: `'6 1000 3000 750 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: non-member duration arithmetic + - * / %
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
