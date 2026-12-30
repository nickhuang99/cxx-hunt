# 12-numeric-move — 支持

**Feature**: Using std::move in numeric algorithms — P0616R0
**Why introduced**: P0616R0 lets the numeric algorithms (accumulate, partial_sum, reduce…) move from their accumulator instead of copying it, a semantic-preserving efficiency fix for move-only-ish value types.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html

## 穿透性用例
- `case.cpp`: std::accumulate over std::vector<std::string> (concatenation result "abc") and over std::vector<int> (sum 10) — the observable semantics that must be preserved by the move change.
- Note: P0616R0 is a QoS/efficiency fix (observable only by counting copies), so the semantics-preserving check is the appropriate penetrating test here.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `r=abc s=10`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
