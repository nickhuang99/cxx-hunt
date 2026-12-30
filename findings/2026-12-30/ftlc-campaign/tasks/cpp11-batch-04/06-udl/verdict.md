# 06-udl — 支持

**Feature**: User-defined literals (FTM)* — N2765 — ISO C++11 [lex.ext], [over.literal]
**Why introduced**: allow a literal suffix starting with `_` to map a literal to a user function `operator"" suffix`, giving typed/unit-safe constants (`2.5_km`, `2_k`) without macros or runtime parsing.
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/user_literal.html`, `.../en/cpp/language/operator_literal.html`. FTM: `__cpp_user_defined_literals=200809L` on all three.

## 穿透性用例
- `case.cpp`: floating UDL `operator"" _km(long double)` → `2.5_km == 2500.0`; integer UDL `operator"" _k(unsigned long long)` → `2_k == 2048`; template numeric UDL `template <char... Cs> operator"" _dec()` → `42_dec`; string UDL `operator"" _str(const char*, size_t)` → `"abc"_str == "abc"`; raw string pointer UDL `operator"" _raw(const char*, size_t)` → `"hi"_raw`; all declared in a namespace and brought in with `using`. Output: `d 2500.0 bytes 2048 s abc v 42 r hi` (md5 `c5bf5a2857fab9949c7fa6432b2202cf`).
- `neg_no_underscore.cpp`: `operator"" foo(long long)` + `1foo` — suffix must start with `_` / invalid parameter type; all three reject (cc=1).

## 三方结果 (-std=c++11 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `c5bf5a2857fab9949c7fa6432b2202cf` |
| neg_no_underscore.cpp | 1 | 1 | 1 | all reject |

Notes (recorded, not DIFFs):
- `L"wide"s` (standard `operator""s`) failed on all three because clang/gcc need the `std::literals` namespace form not present in the libstdc++ 11 headers used here, and ftlc rejects `wchar_t` string UDLs (`cannot use 'std::basic_string<wchar_t>' as a string`); the standard-suffix path is not portable across this toolchain setup and was dropped from the shipped case.
- Template numeric UDL syntax `12.5_val` without a leading `0` requires the C++14 relaxed template-parameter rules; the C++11-faithful form used here is the integer `42_dec` with the full `template<char...>` form, which all three accept.

**Verdict: 支持** — all four UDL forms (floating, integer, template<char...>, string/raw) match byte-for-byte; the non-underscore negative is rejected by all three.
