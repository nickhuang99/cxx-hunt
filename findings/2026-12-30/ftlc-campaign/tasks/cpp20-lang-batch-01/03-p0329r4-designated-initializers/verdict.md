# 03-p0329r4-designated-initializers — DIFF

**Feature**: Designated initializers (FTM)* — P0329R4 — ISO C++20 [dcl.init.aggr]
**Why introduced**: C99-style `.field = value` designators for aggregate initialization, so sparse aggregates can be initialized by member name instead of position.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/aggregate_initialization.html (designated initializers section, since C++20); FTM __cpp_designated_initializers 201707L (all three equal)

## 穿透性用例 (case.cpp)
- P{ .x=1, .y=2 }, P{ .y=5 } (x value-initialized), P{ .x=3 }, nested Outer{ .p={ .y=9 }, .z=4 }, NSDMI applied to non-designated members WithDef{ .b=20 }

## 三方结果 (-std=c++20 -O0)
| case | gcc cc | clang cc | ftlc cc | same out |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | true, md5 `b3fa6a6d354bd43e3ec7e5eebd7087f7` |

Stdout (all three identical): `p1=1,2 p2=0,5 p3=3,0 o=0,9,4 w=1,20,3\n`

Negative: neg_order.cpp (out-of-order designators) and neg_duplicate.cpp (duplicate designator): gcc rc=1, clang rc=0 (clang only warns -Wreorder-init-list / -Winitializer-overrides and accepts — extension), ftlc rc=0 — gcc!=clang so NOT DIFF (recorded as note). neg_mix.cpp (.x = 1, 2 mixed): gcc=1, ftlc=1, clang=0 (clang accepts extension) — note.

## DIFF — negative (ill-formed) case accepted by ftlc
min_designated_non_aggregate.cpp: designated initializer on a NON-aggregate class (has private data member `int x;`) — ill-formed per [dcl.init.aggr] ("designated initializers can be used only with aggregates"); gcc: "designated initializers cannot be used with a non-aggregate type 'NA'", clang: "initialization of non-aggregate type 'NA' with a designated initializer list"; ftlc accepts cc=0 (program runs rc=1 returning n.y=1).

FTM: __cpp_designated_initializers=201707L (gcc 201707L, clang 201707L — all equal)

**Verdict: DIFF** — positive feature use agrees byte-for-byte (md5 b3fa6a6d354bd43e3ec7e5eebd7087f7); the ill-formed edge case is accepted by ftlc while gcc=clang reject → candidate bug, see `issue-draft.md`, `min_*.cpp`, `dedup-search.txt`.