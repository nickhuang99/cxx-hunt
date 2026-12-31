# 09-error-error-code — std::error_code

- **Feature**: std::error_code
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error code.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `lib-156/09-error-error-code/case.cpp: In function 'int main()':`
  - clang err: `lib-156/09-error-error-code/case.cpp:5:24: error: value of type 'std::errc' is not contextually convertible to 'bool'`
  - ftlc err: `lib-156/09-error-error-code/case.cpp:5:24: error: could not convert 'std::errc' to 'bool'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: error_code default ctor / value / category / default_error_condition
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
