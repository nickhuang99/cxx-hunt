# 06-constexpr-initializer-list-utility-tuple — DIFF

**Feature**: constexpr for <initializer_list>, <utility> and <tuple> — N3471
**Why introduced**: N3471 makes <initializer_list> (begin/end/size), <utility> (pair, get, make_pair, swapping/move helpers) and <tuple> (tuple, get, make_tuple, comparisons, tuple->pair conversion) usable in constant expressions.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple.html, .../utility/pair.html, .../utility/integer_sequence.html (synopsis shows initializer_list); ISO draft /mnt/sda3/diabloforum/cxx-2026-12-02/utility.syn.html, pairs.pair.html

## 穿透性用例 (case.cpp)
- static_assert: initializer_list constexpr size/begin/end/end-begin; pair get/make_pair/comparison/equality/converting ctor; tuple get/tuple_size/tuple_element/make_tuple/nested get/operator</==/!=; pair copy in a constexpr function.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `ac1784773367c72fed8086d91e2b6c51` |
| min_static_assert_initializer_list_iter.cpp | 1/NA | 1/NA | 0/0 | DIFF |

Stdout (all three, case.cpp): `3 1 8 2.5 z 1 3 9`

**Verdict: DIFF** — case.cpp agrees on all three (cc=0, run=0, md5 ac178477) — the tuple/pair constexpr surface works. DIFF probe: a static_assert whose condition involves a constexpr initializer_list's iterators is NOT evaluated by ftlc — it emits `warning: static assertion not checked: FTLC cannot evaluate ... [-Wstatic-assert-unchecked]` and exits 0, while gcc=clang reject (`il.begin() + 1 == il.end() - 1` is false -> static assertion failed). Same family as known #888 (false static_assert passes with a warning) and #925/#410 → no new issue. (case.cpp also triggers that warning on its two initializer_list static_asserts: il.size()==3 and *il.begin()...; they are true so the program still agrees, but the checks are unchecked in ftlc.)

FTM: `__cpp_lib_constexpr_utility` = 201811L and `__cpp_lib_constexpr_tuple` = 201811L on ftlc only (C++20 values, undefined for gcc/clang in -std=c++14) → #701-class definition/value difference, not re-reported.

## 探针 (DIFF)
ftlc cc=0 run=0 with warning `static assertion not checked: FTLC cannot evaluate 'il.begin() + 1 == il.end() - 1' [-Wstatic-assert-unchecked]`; gcc=clang cc=1 `static assertion failed` (value is false). Non-constexpr initializer_list runtime iterator arithmetic works on all three.

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
