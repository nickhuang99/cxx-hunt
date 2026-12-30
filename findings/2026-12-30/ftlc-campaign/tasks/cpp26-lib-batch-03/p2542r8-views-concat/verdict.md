# p2542r8-views-concat — views::concat

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/concat_view.html; ISO [range.concat.view]
- **为什么引入**：views::concat joins any number of ranges into one view, preserving random access when all are.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: concat(a{1,2}, empty, c{4,5,6}) distance+iteration, random-access iterator it+=3, end()-it, all-empty boundary. gcc=0 ftlc=0 same md5 591504b5cc301bf526279b3bf7c8848a (5: 1 2 4 5 6|5 2|2|); clang23-libstdc++11 cc=1 (no concat), clang16h control cc=0 identical output.
- **备注**：gcc==ftlc==clang16h identical; clang23 libstdc++-11 lacks views::concat. __cpp_lib_ranges_concat missing ftlc vs 202403L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
