# 04-error-errc-is-error-condition-enum — std::is_error_condition_enum<std::errc>

- **Feature**: std::is_error_condition_enum<std::errc>
- **cppreference（本地镜像）**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/errc/is error condition enum.html`
- **规范**: N2241
- **flags**: -std=c++11 -O0（三方一律）
- **判定**: **支持**
- **实测**: gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=fa1c53cfad89089136b377113339ff82 ; clang run=0 md5=fa1c53cfad89089136b377113339ff82 ; ftlc run=0 md5=fa1c53cfad89089136b377113339ff82
  - gcc out: `'1 0\n'`
- **用例**: `case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**: is_error_condition_enum<errc> is true, for int false
- **环境**: ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-3qpoaopa
