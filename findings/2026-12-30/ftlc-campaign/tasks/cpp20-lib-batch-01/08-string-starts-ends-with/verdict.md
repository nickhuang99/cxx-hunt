# 08-string-starts-ends-with — 支持

**Feature**: String prefix and suffix checking: string(_view) ::starts_with / ends_with (FTM)* — P0457R2
**Why introduced**: P0457R2 adds starts_with/ends_with to basic_string and basic_string_view so prefix/suffix tests are one call instead of substr/compare.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/starts_with.html

## 穿透性用例
- `case.cpp`: starts_with/ends_with on std::string (const char* and char overloads), on std::string_view, and the edge cases: empty string_view argument (true), longer argument than the subject (false), starts_with("") (true).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `1 1 1 1 1 1 | 1 0 1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
