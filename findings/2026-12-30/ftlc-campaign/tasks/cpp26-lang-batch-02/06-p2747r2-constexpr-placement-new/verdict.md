# 06-p2747r2-constexpr-placement-new — 支持 (positive) + DIFF (two ill-formed edges accepted)

**Feature**: constexpr placement new — P2747R2 — ISO C++26 [expr.const] 2.20.2
**Why introduced**: a constant expression may now run a placement new-expression when the selected allocation function is a non-allocating form, the placement argument points to an object transparently replaceable by the created object (or the first element of such an array), and the storage's duration began within the evaluation of E.
**Local sources**: ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.const.html` ((2.20.2.1)/(2.20.2.2)); cppreference `language/constexpr.html`;
**FTM**: `__cpp_constexpr` — gcc/clang 202406L, ftlc 201304L (known #701); no dedicated `__cpp_constexpr_placement_new` macro exists on any of the three.

## 穿透性用例 (case.cpp)
- `constexpr int f() { S s(1); S* p = new (&s) S(7); return p->x; }` + `static_assert(f() == 7);` and a union form `new (&u.s) S(9)` + static_assert.
- Result: gcc=clang=ftlc cc=0, run `7 9`, md5 `1788f01b6c8568d87e6f940fc792af9a` → **支持** the positive feature.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp (valid placement new) | 0 | 0 | 0 | same `7 9` md5 `1788f01b6c8568d87e6f940fc792af9a` |
| edge_destroy_then_new.cpp (destroy then re-new same object) | 0 | 0 | 0 | same (accepted by all 3 after P2747R2 transparent-replaceability) |
| min_arena_buffer.cpp (raw `unsigned char buf[]` storage) | 1 | 1 | **0** | gcc/clang reject; ftlc accepts → DIFF |
| min_double_destroy.cpp (`S s(1); new(&s) S(7); p->~S();` — destroying after lifetime ended because `s` itself still exists) | 1 | 1 | **0** | gcc/clang reject; ftlc accepts → DIFF |

## DIFF (ill-formed accepted by ftlc; gcc=clang reject)
`min_arena_buffer.cpp`:
```cpp
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { alignas(S) unsigned char buf[sizeof(S)] = {}; S* p = new (buf) S(7); return p->x; }
static_assert(f() == 7);
```
- gcc 16.2.0 cc=1 `error: cast from 'void*' ... pointed-to type 'unsigned char [4]' is not similar to 'S'`; clang 23.1.7 cc=1 `placement new would change type of storage from 'unsigned char' to 'S'`; ftlc 0.5.5 cc=0 (static_assert passes, runs 7).
- `min_double_destroy.cpp`: `S s(1); S* p = new (&s) S(7); p->~S();` — destroying S after its lifetime ended → gcc/clang cc=1 (`destroying 's' outside its lifetime`), ftlc cc=0.
- dedup: `dedup-search.txt` ("constexpr placement new" 0 hits only #569 unrelated; "placement new constexpr" total=1 #569 codegen — unrelated).

**Verdict: 支持 positive; DIFF** on the two ill-formed constant-expression edges (ftlc lacks the [expr.const]/2.20.2 transparent-replaceability checks) → `issue-draft.md`.
