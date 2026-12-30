# 07-memory-order-scoped-enum — 支持

**Feature**: Make std::memory_order a scoped enumeration — P0439R0
**Why introduced**: P0439R0 turns std::memory_order into a scoped enum class (memory_order::relaxed …), preventing implicit int conversions and accidental mixing with other enums.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/memory_order.html

## 穿透性用例
- `case.cpp`: static_assert(is_enum and !is_convertible<memory_order,int>); atomic store with std::memory_order::release and load with std::memory_order::acquire using the scoped spelling.
- (probe on the fly) `std::memory_order m = 1;` is rejected by all three (no implicit int -> enum conversion).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `v=7 scoped=1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
