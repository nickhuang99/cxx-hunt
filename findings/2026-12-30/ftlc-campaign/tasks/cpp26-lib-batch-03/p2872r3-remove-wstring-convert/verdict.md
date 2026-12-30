# p2872r3-remove-wstring-convert — Removing std::wstring_convert

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/locale/wstring_convert.html; ISO [depr.locale.stdcvt] removal
- **为什么引入**：wstring_convert (and <codecvt> helpers) are removed in C++26 — locale facets remain the supported path.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp (positive: use_facet<std::ctype<wchar_t>> toupper on wstring): gcc=0 clang=0 ftlc=0 identical md5 a1a8557b63a4447b8e3db563e0f6a9f1 (HI! 3). neg_removed.cpp (wstring_convert + codecvt_utf8): all 3 cc=1 — gcc/clang/libstdc++11: 'codecvt_utf8 is not a member of std', ftlc: 'std::codecvt_utf8 does not name a type'.
- **备注**：支持: all three reject the removed API (removal implemented in ftlc, gcc 16.2 and clang23-11 headers). No FTM for removal.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
