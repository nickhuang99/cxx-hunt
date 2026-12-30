# 07-unordered-map-try-emplace-insert-or-assign — 支持

**Feature**: std::unordered_map::try_emplace, std::unordered_map::insert_or_assign (FTM)* — N4279
**Why introduced**: Same motivating problem as N4279 for map: emplace always constructs/moves its arguments and can move from an rvalue key even when the insertion fails; try_emplace only constructs the value on insertion and does not move the key, insert_or_assign inserts-or-assigns in one call.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/try_emplace.html and /container/unordered_map/insert_or_assign.html — (since C++17).

## 穿透性用例 (case.cpp)
- same shared assertions as the map case: try_emplace on an existing key leaves a=1,p=10 and does not construct a second Val (move-only type), key lvalue stays intact;
- insert_or_assign: new key true, existing overwrite false, new key true; move-only Val assigned in place;
- hint overload (unordered_map has one for erase/insert; here insert_or_assign(mi.end(),...) and try_emplace(m.end(),...));
- rehash via reserve(64) after the calls still lets the previously returned iterators/keys print consistently.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `f81145a15ce1ddac8c1d7653142b6380` |

Stdout (all three): `r1=1 r2=0 a=1 p=10 key=1 ins=1/0 size=3 it3=y/3 h1=4 h2=26 val2=8/80|x=2 y=3 z=26 k=8 n=9 s3=1/1`

**Verdict: 支持** — try_emplace (no-construct on hit, key not moved) and insert_or_assign (insert/overwrite semantics, move-only value) behave identically on all three (md5 f81145a15ce1ddac8c1d7653142b6380).
