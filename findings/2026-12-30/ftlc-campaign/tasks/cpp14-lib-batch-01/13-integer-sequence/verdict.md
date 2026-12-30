# 13-integer-sequence — DIFF

**Feature**: std::integer_sequence (FTM)* — N3658
**Why introduced**: N3658 adds std::integer_sequence<T, Ints...>, index_sequence, make_integer_sequence, make_index_sequence and index_sequence_for so a parameter pack of indices can be generated and deduced (tuple unpacking).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/integer_sequence.html; ISO draft /mnt/sda3/diabloforum/cxx-2026-12-02/utility.syn.html (tuple_size<integer_sequence> is the C++26 [intseq.binding] addition)

## 穿透性用例 (case.cpp)
- static_assert: make_integer_sequence == integer_sequence, index_sequence == integer_sequence<size_t,...>, index_sequence_for, size(), N==0 case, custom unsigned/char element type, empty pack, value_type, constexpr sum over the pack; runtime count_all over an integer_sequence parameter pack.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `67946f5f1955926b04f8dfdca0785fa6` |
| probe_tuple_size_integer_sequence.cpp | 1/NA | 1/NA | 0/0 | DIFF |

Stdout (all three, case.cpp): `total=42 size=3`

**Verdict: DIFF** — case.cpp agrees on all three (cc=0, run=0, md5 67946f5f) — N3658 itself works. DIFF probe: `std::tuple_size<std::make_index_sequence<4>>::value` is accepted by ftlc under -std=c++14 while gcc=clang reject (the tuple_size<integer_sequence> specialization is C++26 [intseq.binding]; gcc --std=c++26 accepts, clang 23.1.7 with libstdc++ 11 does not). Generic std-mode leak (docs/differences.md: every -std=c++<26 compiles C++23 — and ftlc's prelude carries the C++26 specialization). Dedup 0 hits — draft in issue-draft.md.

FTM: `__cpp_lib_integer_sequence` = 201304L on all three (gcc/clang print 201304 without L).

## 探针 (DIFF)
ftlc cc=0 run=0; gcc cc=1 `incomplete type std::tuple_size<...> used in nested name specifier`, clang cc=1 `implicit instantiation of undefined template`. Same in -std=c++17/23 (gcc accepts at -std=c++26).

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
