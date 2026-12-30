# 11-format-arg-visit — 支持

**Feature**: Member std::basic_format_arg::visit() (FTM)* — P2637R3
**Why introduced**: P2637R3 replaces the free visit_format_arg with a member std::basic_format_arg::visit(vis) so format args can be visited directly.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_arg.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |

**FTM**: __cpp_lib_format: ftlc=201907L gcc=202603L clang=(no <format>)

**Verdict: 支持** — case.cpp: gcc and ftlc identical (monostate_visit=7 visit_format_arg=9, md5 b0226b58cbc45740e93a5230093275da) — member visit() dispatches monostate and coexist with visit_format_arg. clang 23.1.7 cc=1 (libstdc++11 has no <format>; control clang+gcc16 headers link fail). -> 支持 (gcc=ftlc).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
