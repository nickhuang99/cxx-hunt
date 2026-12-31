# 03-error-terminate-handler — std::terminate_handler

- **Feature**: std::terminate_handler
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/terminate handler.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=67215d2654cf50b3545026c0f34f5cbf ; clang run=0 md5=67215d2654cf50b3545026c0f34f5cbf ; ftlc run=0 md5=67215d2654cf50b3545026c0f34f5cbf
  - gcc out: `'cur=1 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: set_terminate returns the previous handler (typedef terminate_handler)
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-7fjmsy1g
