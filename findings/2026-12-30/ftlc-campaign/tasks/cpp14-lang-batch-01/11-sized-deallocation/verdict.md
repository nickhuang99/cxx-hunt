# 11-sized-deallocation — DIFF

**Feature**: Sized deallocation (FTM) — N3778 — ISO C++14 [expr.delete] / [basic.stc.dynamic.deallocation] / [class.free]; FTM `__cpp_sized_deallocation=201309L`
**Why introduced**: add `operator delete(void*, std::size_t)` (and array form) as usual deallocation functions, letting implementations pass the object size to the deallocator.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/delete.html`, `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/new.html`; FTM `__cpp_sized_deallocation=201309L` in all three.

## 穿透性用例 (case.cpp)
Class `Sized` with both `operator new`/`operator delete(void*, std::size_t)` and array forms; verify the size passed equals `sizeof(Sized)` and array size (44 with cookie) on `delete p` / `delete[] a`.
Negatives: `neg_unsized_bad.cpp` (= `min_operator_delete_char.cpp`) — class `operator delete(void*, char)`; `probe_decl_only.cpp` — declaration only (gcc/clang accept declaration, diagnose only at delete site).

## 三方结果 (-std=c++14 -O0)
| file | gcc cc/run | clang cc/run | ftlc cc/run | agree |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `cd8b83885557aa09ced526383241c5da` |
| probe_decl_only.cpp | 0/0 | 0/0 | 0/0 | agree |
| neg_unsized_bad.cpp (= min_operator_delete_char.cpp) | 1 | 1 | 0/0 | **DIFF** |

Stdout (all three, case.cpp): `sizeof=12 calls=1 last=12 acalls=1 asize=44`.

## DIFF — invalid class-specific operator delete second parameter accepted
- `min_operator_delete_char.cpp`: `struct B { static void operator delete(void*, char) {} static void* operator new(std::size_t n) { return ::operator new(n); } }; int main() { B* b = new B; delete b; return 0; }`
- gcc 16.2.0: cc=1 `error: no suitable 'operator delete' for 'Bad'`; clang 23.1.7: cc=1 `error: no suitable member 'operator delete' in 'Bad'`; ftlc 0.5.5: cc=0, no diagnostic, rc=0.
- ISO C++14 [class.free]/2-3: the second parameter of a usual class-specific `operator delete` must be `std::size_t` (or the aligned placeholder is a C++17 form); a class-specific `operator delete` whose parameter list is not an allowed form makes `delete` ill-formed.
- Accepted by ftlc in c++14/17/20/23.
- Dedup (`dedup-search.txt`): "operator delete second parameter"/"operator delete char"/"operator delete size_t" → hits #1057/#1098/#1190 (replacement operator new ignoring), #441, #1104, #493, #790, #577, #701 — none about validating the second parameter of a class-specific delete. No duplicate.
- Draft: `issue-draft.md`.

**Verdict: DIFF** — sized-deallocation positive semantics agree (size = 12, array 44), but ftlc fails to diagnose an invalid deallocation signature.
