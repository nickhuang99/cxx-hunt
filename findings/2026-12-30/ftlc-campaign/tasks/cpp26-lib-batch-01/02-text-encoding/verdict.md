# 02-text-encoding — DIFF

**Feature**: std::text_encoding: text encodings identification (FTM)* — P1885R12 P2862R1
**Why introduced**: P1885R12 adds <text_encoding> / std::text_encoding (id enum, literal(), environment(), mib(), name(), aliases()) to identify character encodings portably and at compile time.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/text/text_encoding.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_text_encoding.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_text_encoding.cpp | 0/106 | 1/None | 1/None | false |

**FTM**: __cpp_lib_text_encoding: ftlc=(undefined) gcc=202306L clang=(undefined)

**Verdict: DIFF** — case.cpp + min_text_encoding.cpp: gcc 16.2.0 cc=0 run=0 "mib=106 name=UTF-8 ascii=3 utf8=106 neq=1". ftlc cc=1 "'std::text_encoding' does not name a type" (also min: same); __cpp_lib_text_encoding undefined. clang 23.1.7 cc=1 only because libstdc++ 11 has no <text_encoding> header (control clang+gcc16 headers cc=0, same output as gcc).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
