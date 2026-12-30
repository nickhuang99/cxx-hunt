# p2836r1-p2950r0-const-iterator-convertibility — DR23: std::basic_const_iterator should follow its underlying type's convertibility

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/basic_const_iterator.html; ISO [iterator.const.iter]
- **为什么引入**：basic_const_iterator<It> must only be convertible to basic_const_iterator<const It> when It itself is convertible to const_it (and must not allow conversion to a non-const-iterator capable underlying iterator).
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: CI->CCI converting ctor + !is_convertible_v<CCI,CI> + NoConvIter operator Iter round-trip. gcc=0 clang(libstdc++11)=1(clang16h control cc=0) ftlc=0 run_rc=0, stdout md5 b101b470d5e46fd7aac4d3a0bea56059 identical (10 10 0|20 0|7); clang16h identical.
- **备注**：gcc==ftlc==clang16h identical; clang23 (libstdc++-11 headers) has no basic_const_iterator → not an ftlc diff. __cpp_lib_const_iterator? (no FTM for this DR).
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
