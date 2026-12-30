# 03-result-of-sfinae — DIFF

**Feature**: std::result_of and SFINAE (FTM)* — N3462
**Why introduced**: N3462 makes std::result_of SFINAE-friendly: a non-callable F or wrong argument count yields no `type` member (substitution failure) instead of a hard error, and allows F/ArgTypes to be incomplete, array-of-unknown-bound or (cv) void; adds result_of_t.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/result_of.html; /mnt/sda3/diabloforum/cxx-2026-12-02 (meta.unary / supported ops)

## 穿透性用例 (case.cpp)
- has_result<F, void(Args...)> voider trait proves result_of<S(int)> exists while wrong arity / NotCallable / non-class int are SFINAE failures; result_of_t; result_of<S(char,int&)> overload; cppreference's f<T>(T&) SFINAE overload vs f(U) non-callable overload (prints `non-callable`); pointer to member function and to data member; incomplete arg type inside has_result is a SFINAE failure for all three.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `15e87e7b433d583c7366149ed0607f57` |
| min_static_assert_missing_type.cpp | 1/NA | 1/NA | 0/0 | DIFF |
| probe_result_of_incomplete_in_static_assert.cpp | 1/NA | 1/NA | 0/0 | DIFF |

Stdout (all three, case.cpp): `non-callable
has=1/0 nc=1`

**Verdict: DIFF** — case.cpp agrees on all three (cc=0, run=0, `non-callable\nhas=1/0 nc=1\n`, md5 15e87e7b): the N3462 SFINAE surface is present and identical. DIFF probes: inside a static_assert, a missing-member type is NOT diagnosed — `static_assert(std::is_same<NoType::type, int>::value, "x")` (and `std::result_of<F(Incomplete&)>::type` in the same position) compile with ftlc (cc=0) while gcc=clang reject; outside a static_assert (`bool b = std::is_same<NoType::type,int>::value;`) all three diagnose it. Same root cause as known #410 (`static_assert` condition parsed inside `softly`, src/front/parse_decls.cpp:2350-2382) → known #410, no new issue.

FTM: `__cpp_lib_result_of_sfinae` = 201210L on all three (gcc/clang print 201210 without L suffix).

## 探针 (DIFF)
min_static_assert_missing_type.cpp: ftlc cc=0 run=0 with NO diagnostic; gcc=clang cc=1 (`'type' is not a member of 'NoType'` / `no member named 'type'`). probe_result_of_incomplete_in_static_assert.cpp: ftlc cc=0, gcc=clang cc=1 (`'type' is not a member of 'std::result_of<F(Incomplete&)>'`). Non-static_assert form (k_mech.cpp, not shipped) rejects on all three. Known #410 open (same mechanism, older version); #888/#925/#1223 are the same static-assert-unchecked family.

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
