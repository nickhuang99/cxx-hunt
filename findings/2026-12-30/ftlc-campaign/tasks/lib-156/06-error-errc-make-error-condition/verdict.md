# 06-error-errc-make-error-condition — std::make_error_condition(std::errc)

- **Feature**: std::make_error_condition(std::errc)
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/errc/make error condition.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=632275d40708be055fed59945e7ea017 ; clang run=0 md5=632275d40708be055fed59945e7ea017 ; ftlc run=0 md5=632275d40708be055fed59945e7ea017
  - gcc out: `'eq=1 cat=1 cond=1\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: make_error_condition(errc) and error_code == error_condition equivalence
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
