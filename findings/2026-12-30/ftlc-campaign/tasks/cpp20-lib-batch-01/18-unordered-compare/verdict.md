# 18-unordered-compare — 支持

**Feature**: Comparing unordered containers — P0809R0
**Why introduced**: P0809R0 adds operator== and operator!= to the unordered associative containers (unordered_map/set…) so two unordered containers can be compared by content regardless of bucket order.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/operator_cmp.html

## 穿透性用例
- `case.cpp`: equal unordered_maps with different insertion order compare ==; a different map compares !=; unordered_sets compare ==.
- Negative: relational `a < b` on unordered_map is correctly rejected by all three (P0809R0 adds only ==/!=).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `1 1 0 0 1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
