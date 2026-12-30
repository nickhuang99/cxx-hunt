# 17-version-header — 支持

**Feature**: <version> — P0754R2
**Why introduced**: P0754R2 adds the <version> header gathering all implementation-defined library version macros (__cpp_lib_*) in one place.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/version.html

## 穿透性用例
- `case.cpp`: includes <version> and prints __cpp_lib_span, __cpp_lib_concepts, __cpp_lib_three_way_comparison.
- Outcome: ftlc==clang (span=202002, concepts=202002, threeway=201907); gcc reports __cpp_lib_concepts=202207L (the value bumped by P2503 etc.) — a value difference between gcc and ftlc/clang, i.e. the known #701 FTM family, NOT a new issue.
- Full FTM table checked for the whole batch (see note in verdict.md).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | false |

Stdout (case.cpp, all three): `span=202002 concepts=202207 threeway=201907`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
