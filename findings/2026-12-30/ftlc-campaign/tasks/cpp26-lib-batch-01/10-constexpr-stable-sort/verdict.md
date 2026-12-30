# 10-constexpr-stable-sort — 支持

**Feature**: constexpr stable sorting (FTM)* — P2562R1
**Why introduced**: P2562R1 makes std::stable_sort constexpr so stable sorting can be done in constant expressions.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/stable_sort.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |

**FTM**: __cpp_lib_constexpr_algorithms: ftlc=201806L gcc=202306L clang=201806L

**Verdict: 支持** — case.cpp: gcc and ftlc identical (n=201 zyx, md5 ad77ccf4336e12728693d4dd3ef0b9cd). clang 23.1.7 cc=1 with libstdc++11 headers (no constexpr stable_sort); control clang+gcc16 headers cc=0 run=0 same output "n=201 zyx". -> 支持 (gcc==ftlc; clang-header limitation).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
