# 12-error-error-condition — std::error_condition

- **Feature**: std::error_condition
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error condition.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `lib-156/12-error-error-condition/case.cpp: In function 'int main()':`
  - clang err: `lib-156/12-error-error-condition/case.cpp:8:12: error: cannot convert 'const error_category' to 'int' without a conversion operator`
  - ftlc err: `lib-156/12-error-error-condition/case.cpp:8:45: error: cannot convert 'const std::error_category' to 'int'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: error_condition comparison and default_error_condition
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
