# p2905r2-make-format-args-lvalue — DR20: std::make_format_args now accepts only lvalue references instead of forwarding references

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/make_format_args.html; ISO [format.args]
- **为什么引入**：make_format_args must take lvalue refs only, so a dangling rvalue can no longer be stored (defect fix against dangling format-arg stores).
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: make_format_args(x,name) + vformat + format + make_wformat_args; all three main compilers identical md5 f843a379b6fa0b399d9936b244040d14 (7:ftlc|7 ftlc|1); neg_rvalue.cpp (rvalue arg) rejected by ftlc/gcc/clang16h (cc=1).
- **备注**：gcc==ftlc identical; clang23-libstdc++11 no <format> (clang16h control identical, neg also rejected). __cpp_lib_format 201907L ftlc vs 202603L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
