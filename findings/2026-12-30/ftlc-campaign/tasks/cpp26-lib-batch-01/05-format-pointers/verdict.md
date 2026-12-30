# 05-format-pointers — 支持

**Feature**: Formatting pointers (FTM)* — P2510R3
**Why introduced**: P2510R3 makes std::format("{:p}", ptr) well-defined for void*/const void* (0x-prefixed lowercase, 0x0 for null; :P uppercase) and rejects non-void pointers.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/spec.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |

**FTM**: __cpp_lib_format: ftlc=201907L gcc=202603L clang=(libstdc++11 has no <format>)

**Verdict: 支持** — case.cpp: gcc and ftlc byte-identical (p_len=14 x_prefix=1 null=0x0 default_prefix=1 width_len=20 upper_prefix=1, md5 914e3bb6bd6f93ada4ac4e862ee03aeb). clang 23.1.7 cannot compile <format> with the libstdc++11 header (control clang+gcc16 headers also cannot link). Negative probe (int argument to :p) rejected by gcc and ftlc. -> 支持 (gcc=ftlc).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
