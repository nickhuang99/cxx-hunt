# 13-error-error-condition-is-error-condition-enum — std::is_error_condition_enum

- **Feature**: std::is_error_condition_enum
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error condition/is error condition enum.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c ; clang run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c ; ftlc run=0 md5=3ca38348b7d759088d7bcf7f9567ad5c
  - gcc out: `'1 1 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: is_error_condition_enum<errc> true; user specialization true; int false
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
