# p2591r5-string-string-view-concat — Concatenation of strings and string views

**判定：DIFF**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/operator+.html; ISO [string.concatenate]
- **为什么引入**：operator+ must accept basic_string<charT> on either side of basic_string_view<charT> (concatenation without constructing a temporary string).
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: char form (string+sv, sv+string, chained, prvalue+sv) works: gcc=0 ftlc=0 md5 820b01c1444391b34d9874abfc9495f6 (abcd cdab abcdef xcd). WIDE path lines 12-14: gcc=0 ok; clang16h=0 ok; **ftlc cc=1: 'invalid operands std::wstring and __ftl_ustring_view<wchar_t> to binary operator+'**. min.cpp minimal (wstring+wstring_view) gcc=0/clang16h=0/ftlc=1; u16string+u16string_view same failure in probe; neg_sv_sv.cpp (sv+sv) rejected by all 3 (correct, P2591R5 does not add sv+sv).
- **备注**：DIFF: ftlc only implements P2591R5 for char; source 04df8fc streambuf.hpp:431-435,588 has no basic_string<C> op __ftl_ustring_view<C> overloads. issue-draft.md + min.cpp + dedup-search.txt.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
