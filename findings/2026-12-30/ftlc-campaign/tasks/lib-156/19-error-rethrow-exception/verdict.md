# 19-error-rethrow-exception — std::rethrow_exception

- **Feature**: std::rethrow_exception
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/rethrow exception.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=447c63fafe4300407f3517cecb69a592 ; clang run=0 md5=447c63fafe4300407f3517cecb69a592 ; ftlc run=0 md5=447c63fafe4300407f3517cecb69a592
  - gcc out: `'v=9\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: rethrow_exception rethrows the captured exception
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
