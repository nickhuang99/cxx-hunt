# 09-chrono-time-point-operator-arith2 — time_point operator+ operator-

- **Feature**: time_point operator+ operator-
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time point/operator arith2.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=0b4fd7e2a9b41fcce436c1fabb57c2d9 ; clang run=0 md5=0b4fd7e2a9b41fcce436c1fabb57c2d9 ; ftlc run=0 md5=0b4fd7e2a9b41fcce436c1fabb57c2d9
  - gcc out: `'15 13 5\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: time_point +/- duration and difference
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
