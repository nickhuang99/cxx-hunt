# 08-error-error-category — std::error_category

- **Feature**: std::error_category
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/error category.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **拒绝**
- **实测**: gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `lib-156/08-error-error-category/case.cpp:5:17: error: looser exception specification on overriding virtual function 'virtual const char* mycat::name() const'`
  - clang err: `lib-156/08-error-error-category/case.cpp:5:17: error: exception specification of overriding function is more lax than base version`
  - ftlc err: `lib-156/08-error-error-category/case.cpp:12:65: error: no matching member function for call to 'equivalent(int, mycat)'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: user-derived error_category: name/message/default equivalent/operator==
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
