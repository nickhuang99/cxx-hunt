# 10-remove-cvref — 支持

**Feature**: std::remove_cvref (FTM)* — P0550R2
**Why introduced**: P0550R2 adds the remove_cvref type trait (and _t alias) as the composition of remove_cvref = remove_cv<remove_reference<T>>, the common idiom when perfect-forwarding types.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/remove_cvref.html

## 穿透性用例
- `case.cpp`: static_asserts on const int&, volatile int&&, int[3] (array preserved), void() (function preserved); the ::type form as well, and the negative cases (cv-ref stripped must not touch the pointer).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout (case.cpp, all three): `ok`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
