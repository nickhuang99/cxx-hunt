# 08-udl-chrono-string — 支持

**Feature**: User-defined literals for <chrono> and <string> (FTM)* (FTM)* — N3642
**Why introduced**: N3642 adds the inline-namespace user-defined literals std::string_literals::operator""s and std::chrono_literals operator""h/min/s/ms/us/ns (integer and floating-point literal forms).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/operator_q__q_s.html, operator_q__q_h.html, .../language/user_literal.html; ISO draft /mnt/sda3/diabloforum/cxx-2026-12-02/time.syn.html ([time.duration.literals]: operator""h(unsigned long long) + operator""h(long double))

## 穿透性用例 (case.cpp)
- string literals: "hello"s, embedded NUL (size 5), empty, escapes, explicit qualified operator""s("xy",2); chrono: 2h 90min 3s 250ms 7us 9ns and floating 1.5s/2.5ms/0.5h, type static_asserts, value checks, using-directive in std::chrono; runtime print of size and counts.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `376383cfb8e5828ad904d64b108ef882` |
| probe_chrono_literal_direct_call.cpp | 0/0 | 0/0 | 1/NA | DIFF |

Stdout (all three, case.cpp): `s1=hello s2len=5 nul_at2=1 s3len=0 s4len=11 s5=xy values_ok=1
h=2 min=90 s=3 ms=250 us=7 ns=9 frac=1.50 fms=2.50 fh=0.50 h2=4`

**Verdict: 支持** — case.cpp agrees on all three (cc=0, run=0, md5 376383cf); both UDL families work including the floating literal forms. Probe `operator""h(4)` (direct call with int) is ambiguous on ftlc but accepted by gcc/clang: libstdc++ implements the integer form as a template<char...> literal-operator template, so only the long double overload is callable with an int; the standard (time.syn) declares operator""h(unsigned long long) and operator""h(long double), under which an int argument is genuinely ambiguous — ftlc is conforming, gcc/clang are the outlier (libstdc++ implementation choice) → not a ftlc bug, recorded as note only.

FTM: `__cpp_lib_chrono_udls` and `__cpp_lib_string_udls`: gcc 16.2 = 201304L, clang 23.1.7 = 201304, ftlc 0.5.5 does NOT define either → known #701 class (missing FTM macros), the feature itself works — noted, not re-filed.

## 探针 (DIFF)
ftlc cc=1 `call to 'operator""h' is ambiguous` (candidates unsigned long long / long double, int->both is a conversion); gcc=clang cc=0 run=0 output `16 4.0`. Literal forms 2h/1.5s work identically on all three.

See `issue-draft.md` and `dedup-search.txt` for the duplicate check.
