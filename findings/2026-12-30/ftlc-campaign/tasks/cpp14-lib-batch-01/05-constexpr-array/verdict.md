# 05-constexpr-array — DIFF

**Feature**: constexpr for <array> — N3470
**Why introduced**: N3470 makes the const member functions of std::array (operator[] const, at() const, front/back const, data() const, begin/end const) and get<I> constexpr so a constexpr array can be read at compile time.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/array.html, .../container/array/operator_at.html, .../at.html, .../data.html, .../begin.html

## 穿透性用例 (case.cpp)
- static_assert on constexpr array: operator[] const, front/back, size/empty/max_size, at() const, get<I>, tuple_size/tuple_element; constexpr function reading a local array through a const reference; empty array; runtime copy+mutation print.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `bdd1f488c00dac01c1e631c2b6cdc52b` |
| min_constexpr_array_at_out_of_range.cpp | 1/NA | 1/NA | 0/-6 | DIFF |

Stdout (all three, case.cpp): `10 40 9 40 4 15`

**Verdict: DIFF** — case.cpp agrees on all three (cc=0, run=0, md5 bdd1f488) — N3470's const accessors work on ftlc. DIFF probe: `constexpr std::array<int,3> a = {{1,2,3}}; constexpr int x = a.at(5);` — ftlc cc=0 (and the binary aborts rc=-6 at run: `array::at: __n (which is 5) >= _Nm (which is 3)`), gcc=clang cc=1 (out-of-range throw is not a constant expression / non-constexpr throw path). Related known #1303 (constexpr std::string out-of-bounds, not array); dedup 0 hits for array::at — draft in issue-draft.md.

FTM: no __cpp_lib_constexpr_array macro exists; ftlc defines __cpp_lib_constexpr_algorithms etc. (unrelated); no FTM difference for this feature.

## 探针 (DIFF)
ftlc cc=0, run rc=-6 (SIGABRT from std::out_of_range); gcc 16.2 cc=1 `call to non-'constexpr' function void std::__throw_out_of_range_fmt(...)`, clang 23.1.7 cc=1 `constexpr variable 'x' must be initialized by a constant expression`. Same at -std=c++17/20/23 (gcc ftlc cc=0 still, clang rejects). In-range at(1) works on all three; `constexpr int x = a[5]` (operator[]) is rejected by ftlc (warning only, rc=1) — the gap is specifically at().

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
