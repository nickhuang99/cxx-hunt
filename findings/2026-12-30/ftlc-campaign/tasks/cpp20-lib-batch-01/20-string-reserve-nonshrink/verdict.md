# 20-string-reserve-nonshrink — 支持

**Feature**: std::basic_string::reserve() should not shrink — P0966R1
**Why introduced**: P0966R1 makes basic_string::reserve(n) a non-binding request that never reduces capacity (and deprecates the no-argument reserve() overload, removing it in C++26).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/reserve.html

## 穿透性用例
- `case.cpp`: reserve(10) on a 100-char string must keep capacity >= before (never shrink); reserve(500) must grow; size unchanged.
- `min_noarg_reserve.cpp` (DIFF minimal repro): `std::string s("abc"); s.reserve();` under -std=c++20 — the no-argument overload is deprecated (not removed) in C++20, so gcc 16.2.0 and clang 23.1.7 accept (with only a -Wdeprecated-declarations warning) while ftlc 0.5.5 rejects it with `error: too few arguments to function call`; the overload is only removed in C++26.

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_noarg_reserve.cpp | 0/0 | 0/0 | 1/None | false |

Stdout (case.cpp, all three): `keep=1 size=100 | grow=1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
