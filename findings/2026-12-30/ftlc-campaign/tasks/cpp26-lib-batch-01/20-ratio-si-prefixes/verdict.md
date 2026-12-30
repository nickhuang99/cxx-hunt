# 20-ratio-si-prefixes — 支持

**Feature**: Adding the new 2022 SI prefixes on ratios: std::quecto, std::ronto, std::ronna, and std::quetta (FTM)* — P2734R0
**Why introduced**: P2734R0 adds the 2022 SI prefixes to <ratio>: quecto/ronto/yocto/zepto and ronna/quetta, each declared only if both constants fit intmax_t.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/ratio/ratio.html ; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/ratio.si.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| probe_intmax.cpp | 1/None | 1/None | 1/None | false |
| probe_names.cpp | 1/None | 1/None | 1/None | false |

**FTM**: __cpp_lib_ratio: ftlc=(undefined) gcc=202306L clang=(undefined)

**Verdict: 支持** — case.cpp: all three agree (intmax_bits=64 max=9223372036854775807 pico=1000000000000, md5 7f43a3913a9b1fb44d2ebbb147a2c2f7): with a 64-bit intmax_t [ratio.si]/1 means none of quecto/ronto/yocto/zepto/ronna/quetta is declared. probe_names.cpp: all three reject cc=1 (std::quecto not declared). Per [ratio.si]/1 this is the correct behaviour on this host, so the absence of the names is not a defect here -> 支持 (three-way consistent).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
