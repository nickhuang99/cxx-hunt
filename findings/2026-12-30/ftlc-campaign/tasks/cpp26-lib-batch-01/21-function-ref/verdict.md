# 21-function-ref — 支持

**Feature**: std::function_ref: type-erased callable reference (FTM)* — P0792R14
**Why introduced**: P0792R14 adds std::function_ref<R(Args...)> — a non-owning type-erased callable reference (cheap, no allocation) for passing lambdas/functions as parameters.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function_ref.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |

**FTM**: __cpp_lib_function_ref: ftlc=202603L gcc=202603L clang=(undefined)

**Verdict: 支持** — case.cpp: gcc and ftlc byte-identical (f=5 g=15 h=3 d=17, md5 6a37b9d2… see result.txt): function pointer, capturing lambda, array lambda, copy of function_ref all work. clang 23.1.7 cc=1 (libstdc++11 has no std::function_ref; control clang+gcc16 headers cc=0 same output as gcc). -> 支持 (gcc=ftlc).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
