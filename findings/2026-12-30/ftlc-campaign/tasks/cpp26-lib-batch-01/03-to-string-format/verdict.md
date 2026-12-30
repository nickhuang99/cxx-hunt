# 03-to-string-format — DIFF

**Feature**: Arithmetic overloads of std::to_string and std::to_wstring use std::format (FTM)* — P2587R3
**Why introduced**: P2587R3 specifies std::to_string for floating-point types as std::format("{}", v): shortest round-trip form ("0.1", "3", "1e+20") instead of printf "%f".
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/to_string.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_to_string.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | false |
| min_to_string.cpp | 0/0 | 0/0 | 0/0 | false |

**FTM**: __cpp_lib_to_string: ftlc=(undefined) gcc=202306L clang=(undefined, libstdc++11 header)

**Verdict: DIFF** — case.cpp + min_to_string.cpp: gcc prints [0.1][0.1][3][1e+20][123456789]wlen=3 (P2587R3). ftlc prints the old printf style [0.100000][0.100000][3.000000][100000000000000000000.000000][123456789]wlen=8. clang(matrix, libstdc++11) prints the same old style as ftlc; control clang+gcc16-headers prints the gcc output. -> gcc==clang(control)!=ftlc.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
