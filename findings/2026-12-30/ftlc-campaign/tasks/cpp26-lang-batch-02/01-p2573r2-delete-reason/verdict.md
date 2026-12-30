# 01-p2573r2-delete-reason — DIFF

**Feature**: `= delete("reason");` — deleted function definitions with a message — P2573R2 — ISO C++26 [dcl.fct.def.delete]
**Why introduced**: a deleted function currently gives no clue why; the unevaluated-string operand carries the reason and a conforming compiler is recommended to emit it in the diagnostic (`[dcl.fct.def.delete]/2` Recommended practice).
**Local sources**: cppreference `feature_test.html` (`__cpp_deleted_function 202403L (C++26) P2573R2`); ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.fct.def.delete.html`.
**FTM**: `__cpp_deleted_function 202403L` — ftlc / gcc / clang all three agree.

## 穿透性用例 (case.cpp)
- deleted copy ctor with a message + defaulted move; overload deleted with message paired with the surviving `f(long)`; run + print.

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out `42`, md5 `50a2fabfdd276f573ff97ace8b11c5f4` |
| neg_call_deleted.cpp | 1 | 1 | 1 | all reject (delete message in the diagnostic) |

## DIFF — a deleted DESTRUCTOR is not diagnosed by ftlc
`min_dtor_delete.cpp`:
```cpp
struct S { ~S() = delete("S may not be destroyed on the stack"); };
int main() { S s; return 0; }
```
- gcc 16.2.0 cc=1 `error: use of deleted function 'S::~S()'`; clang 23.1.7 cc=1 `error: attempt to use a deleted function: S may not be destroyed on the stack`; ftlc 0.5.5 cc=0, runs rc=0.
- `min_dtor_delete_plain.cpp` (the same with a plain `= delete;`, no message) shows it is NOT the P2573R2 message: ftlc cc=0 too — the `[class.dtor]` / `[dcl.fct.def.delete]` rule that a deleted destructor is ill-formed to call is not enforced on stack construction. (The deleted ctor/copy-assign members ARE diagnosed by ftlc: `neg_call_deleted.cpp` cc=1, `S(){...} = delete("nope")` in probes cc=1.)
- Note: `d01` probe (`~S() = delete;` + member call) also ftlc cc=0 while gcc/clang cc=1 → the whole "deleted dtor used" path is missing in ftlc.
- min_* files: `min_dtor_delete.cpp`, `min_dtor_delete_plain.cpp`; dedup: `dedup-search.txt`.

**Verdict: DIFF** (positive case agrees byte-for-byte; ill-formed `~S() = delete` use accepted by ftlc while gcc=clang reject) → candidate bug, see `issue-draft.md`.
