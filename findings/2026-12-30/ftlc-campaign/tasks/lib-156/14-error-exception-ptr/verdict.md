# 14-error-exception-ptr — std::exception_ptr

- **Feature**: std::exception_ptr
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/exception ptr.html`
- **规范**: N2179
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=36101872cfbf62764751a14939bf9d15 ; clang run=0 md5=36101872cfbf62764751a14939bf9d15 ; ftlc run=0 md5=36101872cfbf62764751a14939bf9d15
  - gcc out: `'null=1 bool=0 eq=1\nset=1 bool=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: exception_ptr null state and equality
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
