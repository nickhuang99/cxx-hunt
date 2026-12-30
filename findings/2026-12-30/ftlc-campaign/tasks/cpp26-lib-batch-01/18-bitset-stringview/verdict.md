# 18-bitset-stringview — DIFF

**Feature**: Interfacing std::bitset with std::string_view (FTM)* — P2697R1
**Why introduced**: P2697R1 adds explicit bitset constructors from basic_string_view (and to_string overloads) so bitsets can be built directly from string_view (throwing std::invalid_argument on bad chars).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/bitset/bitset.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_bitset_sv.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_bitset_sv.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_bitset: ftlc=202306L gcc=202306L clang=(undefined)

**Verdict: DIFF** — case.cpp + min_bitset_sv.cpp: gcc cc=0 run=0 "count=4 s=10101010 invalid_argument". ftlc cc=1 "no matching constructor for call to 'std::bitset<8>(std::string_view)'". clang 23.1.7 cc=1 (libstdc++11 lacks the string_view ctor); control clang+gcc16 headers cc=0 same as gcc -> gcc==clang(control)!=ftlc.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
