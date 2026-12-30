# 03-floating-point-atomic — DIFF

**Feature**: Floating-point atomic (FTM)* — P0020R6
**Why introduced**: P0020R6 gives std::atomic<float>/<double> the arithmetic member set from [atomics.types.float] (fetch_add, fetch_sub, +=, -=, ++, --) so floating-point counters/accumulators can be updated atomically.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic.html

## 穿透性用例
- `case.cpp`: atomic<double> compare_exchange_strong / exchange / fetch_add(1.0) / load; atomic<float> load; results verified numerically.
- `min_atomic_mul.cpp` (DIFF minimal repro): `std::atomic<double> d(1.0); d *= 2.0;` — [atomics.types.float] defines only fetch_add, fetch_sub, operator+=, operator-=, ++, --; `*=`/`/=` are NOT part of the interface.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_atomic_mul.cpp | 1/None | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `ok=1 prev=3.25 add=4.50 now=5.50 f=2.50`

**Verdict: DIFF** — see result.txt for exact per-compiler stderr first line + md5s.
