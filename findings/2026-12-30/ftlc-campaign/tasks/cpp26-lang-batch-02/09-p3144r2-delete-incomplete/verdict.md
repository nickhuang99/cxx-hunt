# 09-p3144r2-delete-incomplete — DIFF (ill-formed program accepted by ftlc)

**Feature**: Deleting a pointer to an incomplete type should be ill-formed — P3144R2 — ISO C++26 [expr.delete]/4
**Why introduced**: `delete p` where `p` points to an incomplete class type has undefined behaviour (the compiler cannot call a destructor it cannot see); C++26 makes it ill-formed in all contexts (C++11-23 it was UB/only warned).
**Local sources**: cppreference `language/expressions/delete.html`/ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.delete.html` §4 ("If the object being deleted has incomplete class type at the point of deletion, the program is ill-formed").
**FTM**: none.

## 穿透性用例 (case.cpp + min + neg)
- `struct S; void del(S* p) { delete p; }` (incomplete) — must be ill-formed.
- `neg_complete_ok.cpp`: complete `S` with destructor — must compile/run; all three agree (out `dtor` md5 `c4d0ed3518089dff7521dc392051c9e5`).

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 1 | 1 | **0** | gcc/clang reject (`-Wdelete-incomplete` error / `cannot delete pointer to incomplete type`); **ftlc cc=0**, runs rc=0 |
| min_delete_incomplete.cpp | 1 | 1 | **0** | same minimal 3-line repro |
| neg_complete_ok.cpp | 0 | 0 | 0 | same out md5 `c4d0ed3518089dff7521dc392051c9e5` |

**DIFF**: ftlc accepts `delete p;` on a pointer to incomplete type (cc=0) — P3144R2 requires a diagnostic. Probe `09b` (`struct S; void del(S* p){ delete p; } struct S{~S();}`) same: ftlc cc=0, gcc/clang cc=1.
- dedup: `dedup-search.txt` ("delete incomplete type" total=2 — #211 unrelated, #701 unrelated; "incomplete type delete" total=3 — #875/#211/#701 unrelated).
**Verdict: DIFF** → `issue-draft.md`, min_delete_incomplete.cpp.
