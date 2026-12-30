# p3107r5-p3235r3-efficient-print — DR23: Permit an efficient implementation of std::print

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/print.html; ISO [print.fun]; P3107R5, P3235R3 (vprint_nonunicode, FILE* overloads)
- **为什么引入**：print/println gain FILE* overloads and vprint_nonunicode/vprint_unicode so the implementation can write directly without locking/std::string construction.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: print(stdout, ...), println(stderr, ...), vprint_nonunicode(stdout, ..., make_format_args(v)), print("plain {}", 3). gcc=0 ftlc=0 identical md5 ab9cdf52a4163acab73c4180878ca378 (p 1 x|v 5|plain 3|); clang23-libstdc++11 cc=1 (no <print>), clang16h cc=0 identical.
- **备注**：gcc==ftlc==clang16h identical. __cpp_lib_print 202207L ftlc vs 202406L gcc → known #701 (P3107R5 P3235R3 part is present: FILE* + vprint_nonunicode compile and run).
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
