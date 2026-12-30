# 06-map-try-emplace-insert-or-assign — 支持

**Feature**: std::map::try_emplace, std::map::insert_or_assign (FTM)* — N4279
**Why introduced**: try_emplace avoids constructing/moving the mapped value (and its arguments) when the key is already present, unlike emplace; insert_or_assign gives a single operation that inserts or overwrites an existing element and returns pair<iterator,bool>; the key lvalue is not moved.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/try_emplace.html and /container/map/insert_or_assign.html — (since C++17) overloads with and without a hint; try_emplace does not move from rvalue keys when no insertion happens; insert_or_assign assigns to the mapped value if the key exists.

## 穿透性用例 (case.cpp)
- a count-down stop: try_emplace on an existing key must NOT construct the mapped value — proven with a move-only Val(deleted copy, unique_ptr) and by the returned values a=1,p=10 remaining unchanged on the second try_emplace;
- a std::string key lvalue stays intact (key=1) after try_emplace;
- insert_or_assign returns pair<iterator,bool>: first insert true, overwrite false, new key true (ins=1/0);
- move-only mapped type in insert_or_assign (Val(7,70) inserted, Val(8,80) assigned in place);
- hint overloads: try_emplace(m.end(),...) returns an iterator (h1=4), insert_or_assign(mi.end(),'z',26) overwrites z=26 (h2=1).

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `34c3de789b14d7e827826cbc26b77a3b` |

Stdout (all three): `r1=1 ok2=0 a=1 p=10 key=1 ins=1/0 size=3 it3=y/3 h1=4 h2=1 val=1/0,8|assigned x=2 y=3 z=26 k=8/80 n=9/90`

**Verdict: 支持** — No-construction-on-hit, key-not-moved, pair<iterator,bool> return and hint overloads all behave identically on all three (md5 34c3de789b14d7e827826cbc26b77a3b). try_emplace/insert_or_assign on std::map are present and functional.
