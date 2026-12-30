# 04-format-check-dynamic-spec — DIFF

**Feature**: Type checking format args (FTM)* — P2757R3
**Why introduced**: P2757R3 adds basic_format_parse_context::check_dynamic_spec<Args...>(id) / check_dynamic_spec_integral(id) / check_dynamic_spec_string(id) so a user formatter can type-check a dynamic width/precision argument at compile time.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/format/basic_format_parse_context.html

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_check_dynamic_spec.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_check_dynamic_spec.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_format: ftlc=201907L gcc=202603L clang=(no <format> in libstdc++11)

**Verdict: DIFF** — case.cpp + min_check_dynamic_spec.cpp: gcc cc=0 run=0 "ok". ftlc cc=1 "no member function named check_dynamic_spec_integral in std::basic_format_parse_context<char>" (also check_dynamic_spec / check_dynamic_spec_string absent). clang 23.1.7 cc=1 (libstdc++11 has no <format>; control clang+gcc16 headers also cc=1, a clang consteval limitation at libstdc++16 format:343) -> gcc implements, ftlc does not; clang cannot confirm.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
