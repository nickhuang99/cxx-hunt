# 01-charconv-to-chars-result — DIFF

**Feature**: Testing for success or failure of <charconv> functions (FTM)* — P2497R0
**Why introduced**: P2497R0 adds to_chars_result::operator bool() / from_chars_result::operator bool() so a charconv result can be tested directly instead of inspecting .ec.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/to_chars_result.html (Example: `if (auto result = std::to_chars(...))` guarded by __cpp_lib_to_chars >= 202306L)

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_bool.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_bool.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_to_chars: ftlc=201611L gcc=202306L clang=201611L

**Verdict: DIFF** — case.cpp + min_bool.cpp: gcc 16.2.0 implements operator bool (cc=0 run=0; "trunc=0 ec=75 / num=1 len=2 val=42"). ftlc 0.5.5 cc=1 "cannot convert std::to_chars_result to bool" and keeps __cpp_lib_to_chars=201611L. clang 23.1.7 (libstdc++ 11) cc=1; control clang+gcc16-headers cc=0 same output as gcc -> gcc==clang(control)!=ftlc.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
