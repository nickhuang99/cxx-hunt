# 07-error-errno — <cerrno> errno macro

- **Feature**: <cerrno> errno macro
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/errno.html`
- **规范**: N3337 19.4
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; clang run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; ftlc run=0 md5=4439a7a296ee24e78e402d0cd534fa27
  - gcc out: `'1 1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: errno set to ERANGE by out-of-range strtol
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
