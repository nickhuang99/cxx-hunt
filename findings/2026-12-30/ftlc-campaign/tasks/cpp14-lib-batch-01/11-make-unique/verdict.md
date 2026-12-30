# 11-make-unique — 支持

**Feature**: std::make_unique (FTM)* — N3656
**Why introduced**: N3656 adds std::make_unique<T>(args...) and std::make_unique<T[]>(n) so unique_ptr objects can be created without an exposed raw new (exception safety, no raw new in user code).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/unique_ptr/make_unique.html

## 穿透性用例 (case.cpp)
- make_unique<S>(1,2.5) on a non-copyable type, make_unique<int>(42), forwarded string ctor args, move-only payload unique_ptr, make_unique<int[]>(4) value-initialized to zero + subscript write, move-out ownership; static_assert return types unique_ptr<S> / unique_ptr<int[]>; runtime print.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `e50de66c63a6b7a4d12d0a87240f19b0` |

Stdout (all three, case.cpp): `a=1 b=2.5 pi=42 ps=xxx mo=1 zeros=1 arr2=9 moved=1`

**Verdict: 支持** — case.cpp agrees on all three (cc=0, run=0, md5 e50de66c). Also checked that make_unique<T[]>() (no argument, C++20 P0674R1) is rejected by all three under -std=c++14 — consistent.

FTM: `__cpp_lib_make_unique` = 201304L on all three (gcc/clang print 201304 without L).
