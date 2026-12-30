# p2867r2-remove-strstream — Removing deprecated strstreams

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/strstream.html; ISO [depr.str.strstreams] removal
- **为什么引入**：the deprecated <strstream> header/classes are removed in C++26; <sstream> is the replacement.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp (positive, <sstream> istringstream/ostringstream): gcc=0 clang=0 ftlc=0 identical md5 99e53c11a7184b49fce87cebadf468cb (hi42 4). neg_removed.cpp (#include <strstream> + std::istrstream): **ftlc cc=1 (use of undeclared identifier 'istrstream')** — removed as required; gcc 16.2.0 cc=0 and clang23/linkstdc++11 cc=0 (libstdc++ still ships backward/strstream header), clang16h cc=1 (file not found).
- **备注**：支持: ftlc removes <strstream> as P2867R2 requires (ftlc also has no <strstream> per docs/differences.md 'No C++98 binders or <strstream>'); gcc/clang with libstdc++-11 still provide the deprecated backward header (header lag, not an ftlc defect).
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
