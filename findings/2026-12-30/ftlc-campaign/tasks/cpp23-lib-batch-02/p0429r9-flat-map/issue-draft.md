# issue-draft · P0429R9 — ftlc accepts binding a non-const lvalue reference to a class-type prvalue

**Title**: ftlc accepts `auto& r = make();` for a user-defined class (non-const lvalue ref bound to prvalue) — [dcl.init.ref]
**Version**: ftlc 0.5.5 (x64-linux), source revision 04df8fc49ed8
**Severity**: accepts-ill-formed (found via `auto& r = *flat_map.begin();`, but generalizes to any class type)

## Minimal repro (generalized, no flat_map)
```cpp
#include <cstdio>
struct P { int& a; int& b; };
P make(int& x, int& y) { return P{x, y}; }
int main(){ int x=1,y=2; auto& r = make(x,y); std::printf("%d\n", r.a); }
```
(also `neg_general_class_prvalue.cpp`, `neg_lvalue_ref_to_prvalue.cpp` (flat_map), plus scalar control: `auto& r = makeInt();` is rejected by ftlc correctly)

## Observed
| compiler | compile rc | run |
|---|---|---|
| gcc 16.2.0 | 1 | error: cannot bind non-const lvalue reference of type 'P&' to an rvalue of type 'P' |
| clang 23.1.7 | 1 | error: non-const lvalue reference to type 'P' cannot bind to a temporary of type 'P' |
| ftlc 0.5.5 | 0 | prints 1 |

Control: `auto& r = makeInt();` (returns `int`) → ftlc rejects (cc=1), so the missing check is specific to **class-type**
prvalues (the same path is hit by `auto& r = *fm.begin();` where flat_map's iterator returns `pair<const int&,int&>` by value).

## Expected
[dcl.init.ref] p5: a reference to non-const lvalue type cannot bind to an rvalue (temporary / prvalue) of class type —
gcc and clang reject; ftlc must reject too. C++26 has no change here.

## Related
No duplicate issue found in the search log (`dedup-search.txt`); #1126 (`polymorphic_allocator` copies a mutable pair as const)
is a different symptom in the same area but does not cover this accept-ill-formed case.
