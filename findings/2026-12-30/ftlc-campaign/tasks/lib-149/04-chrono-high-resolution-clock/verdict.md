# 04-chrono-high-resolution-clock — std::chrono::high_resolution_clock

- **Feature**: std::chrono::high_resolution_clock
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/high resolution clock.html`
- **规范**: N2661
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4db6a572374c844a657c8fe94bb78b61 ; clang run=0 md5=4db6a572374c844a657c8fe94bb78b61 ; ftlc run=0 md5=4db6a572374c844a657c8fe94bb78b61
  - gcc out: `'1 1000000000 1 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: now()/period; is_steady is implementation-defined so not printed
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-soekzwgr
