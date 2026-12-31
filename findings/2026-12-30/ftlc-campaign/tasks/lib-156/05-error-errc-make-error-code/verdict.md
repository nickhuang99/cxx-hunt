# 05-error-errc-make-error-code — std::make_error_code(std::errc)

- **Feature**: std::make_error_code(std::errc)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/errc/make error code.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=d534bd529a24192f88fc6ddff485cfe8 ; clang run=0 md5=d534bd529a24192f88fc6ddff485cfe8 ; ftlc run=0 md5=d534bd529a24192f88fc6ddff485cfe8
  - gcc out: `'ec=1 cat=1 val=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: make_error_code(errc) yields generic_category code
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
