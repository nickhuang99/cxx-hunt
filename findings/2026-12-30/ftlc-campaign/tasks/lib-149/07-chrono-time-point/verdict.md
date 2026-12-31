# 07-chrono-time-point — std::chrono::time_point

- **Feature**: std::chrono::time_point
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time point.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=ce004816e75bcb61409832b39bd0a182 ; clang run=0 md5=ce004816e75bcb61409832b39bd0a182 ; ftlc run=0 md5=ce004816e75bcb61409832b39bd0a182
  - gcc out: `'0 2500 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: default epoch / duration ctor / compare
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
