# 12-variant-visit — DIFF

**Feature**: Member std::variant::visit() (FTM)* — P2637R3
**Why introduced**: P2637R3 (with P2162R2) adds member std::variant::visit(vis) so visitation works as a member and for classes derived from variant.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variant/visit2.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_visit_mixed_return.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |
| min_visit_mixed_return.cpp | 1/None | 1/None | 0/1 | false |

**FTM**: __cpp_lib_variant: ftlc=202102L gcc=202306L clang=202102L (libstdc++11)

**Verdict: DIFF** — case.cpp: gcc and ftlc identical (r=8 r2=4 md5 df24cb53f3bd7fdcd2f1073eb508a1a9). clang matrix cc=1 (libstdc++11 has no member visit); control clang+gcc16 headers cc=0 same output. min_visit_mixed_return.cpp: `v.visit([](auto x){ ... return 1; ... return 2.0; })` must be ill-formed ([variant.visit] requires identical return types); gcc=clang cc=1, ftlc cc=0 and runs (rc=1). -> DIFF; likely same root cause as open issue #998 item 2 (std::visit accepts mixed return types).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
