# p1068r11-generate-random — std::ranges::generate_random

**判定：ftlc-unsupported**

- **规范依据 / 引用**：cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/generate_random.html; ISO [alg.generate.random]
- **为什么引入**：ranges::generate_random fills a range from a uniform_random_bit_generator or distribution — the ranges counterpart of generate.
- **实测**（-std=c++26 -O0，三方）：见 result.txt / cmd.txt
  case.cpp: ranges::generate_random(v, mt19937). gcc 16.2.0 cc=1 ('generate_random is not a member of std::ranges; did you mean generate_n?'); clang23 cc=1; clang16h cc=1; ftlc cc=1 ('use of undeclared identifier ranges' — ftlc's <random> does not pull in namespace ranges unless <ranges>/<algorithm> included, probe g3/t7). NOT implemented by any of the three → cannot be a DIFF.
- **备注**：none of the 3 implements P1068R11 at -std=c++26 (gcc 16.2 libstdc++ lacks it too) → no ftlc-specific defect, no issue; labelled ftlc-unsupported for the ledger. Note: ftlc also quirks the diagnostic to 'ranges' not declared when only <random> is included.
- env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic ; -std=c++26 -O0 ; sandbox /tmp/ftlc-c26b03-*
