# 13-p3176r1-oxford-variadic-comma — 支持 (all 3 accept both spellings; gcc/clang warn, ftlc silent)

**Feature**: Oxford variadic comma — P3176R1 — ISO C++26 [dcl.fct] / [depr.ellipsis.comma]
**Why introduced**: the pre-C++26 syntax `void f(int...)` (no comma before `...`) is deprecated; the standard spelling is `void f(int, ...)`.
**Local sources**: ISO draft `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.fct.html` ("A parameter-declaration-clause of the form parameter-declaration-list ... is deprecated ([depr. ellipsis. comma])"); cppreference `compiler_support/26.html` P3176R1 gcc 15, clang 20.
**FTM**: none.

## 穿透性用例 (case.cpp)
- declares `void old_style(int...);` and `void new_style(int, ...);` + a real variadic function `sum(int n, ...)` with va_list, calls it (sum(3,1,2,3)==6).

## 三方结果 (-std=c++26 -O0)
| case | gcc_cc | clang_cc | ftlc_cc | run | diagnostics |
|---|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same out `6`, md5 `9ae0ea9e3c9c6e1b9b6252c8395efdc1` | gcc: warning `omission of ',' before varargs '...' is deprecated in C++26 [-Wdeprecated-variadic-comma-omission]`; clang: warning `declaration of a variadic function without a comma before '...' is deprecated [-Wdeprecated-missing-comma-variadic-parameter]`; **ftlc: no diagnostic** (see result-note.txt) |

**Verdict: 支持** — both spellings accepted, behaviour identical; deprecation warning difference (ftlc silent, gcc/clang warn) is a diagnostic-quality note, not a behavioural DIFF (all cc=0 and run alike). Not a bug report.
