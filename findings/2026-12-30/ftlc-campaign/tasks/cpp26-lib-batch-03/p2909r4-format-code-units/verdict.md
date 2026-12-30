# p2909r4-format-code-units — DR20: Fix formatting of code units as integers

**判定：支持**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/spec.html (integer presentation types for char/wchar_t ...); ISO [format.string.std]; P2909R4
- **为什么引入**：char/wchar_t/char8_t/char16_t/char32_t arguments with integer presentation types ({:d}, {:#x}) must format the numeric value, while {} still prints the character.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: {:d} on char/wchar_t/char16_t/char32_t/char8_t and {:#x} on unsigned char. ftlc cc=0 run_rc=0 out md5 9220c0f7ec24788dbc4748ba369dc376 (65 0xff 66 67 68 69 Z). gcc 16.2.0 cc=1 (formatter<wchar_t,char> disabled: __is_formattable_integer<wchar_t>=false in format:2852); clang23-libstdc++11 no <format>, clang16h == gcc (cc=1 same static_assert).
- **备注**：ftlc implements P2909R4 for all five code-unit types (standard-conformant per [format.formatter.spec]); gcc 16.2.0 only covers char/unsigned char (libstdc++ behind). not a DIFF. __cpp_lib_format_uchar missing in ftlc vs 202311L gcc → known #701.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
