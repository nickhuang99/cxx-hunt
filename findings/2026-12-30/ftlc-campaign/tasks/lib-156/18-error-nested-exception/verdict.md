# 18-error-nested-exception — std::nested_exception

- **Feature**: std::nested_exception
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/nested exception.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=e3173bf7c4743bd311d838e57d62c7cd ; clang run=0 md5=e3173bf7c4743bd311d838e57d62c7cd ; ftlc run=0 md5=e3173bf7c4743bd311d838e57d62c7cd
  - gcc out: `'null=1\nhas=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: nested_exception nested_ptr null before, set after throw_with_nested
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
