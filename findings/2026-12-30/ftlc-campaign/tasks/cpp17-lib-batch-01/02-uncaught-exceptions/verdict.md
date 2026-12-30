# 02-uncaught-exceptions — 支持

**Feature**: std::uncaught_exceptions() (FTM)* — N4259
**Why introduced**: Replace the boolean std::uncaught_exception() with a counter of in-flight exceptions so a destructor can distinguish 'committing normally' (count 0) from 'unwinding' (count > 0) even when nested.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/error/uncaught_exception.html — std::uncaught_exceptions() (since C++17, returns int); deprecated std::uncaught_exception() (until C++20).

## 穿透性用例 (case.cpp)
- destructor of a local in normal scope sees 0;
- destructor while an exception is in flight sees 1;
- destructor while a nested exception is being handled (inside catch) and on rethrow still sees 1, and the counter returns to 0 after all handlers;
- deprecated bool std::uncaught_exception() agrees (0) in the normal path.

## 三方结果 (-std=c++17 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `d6b66fce2cafde4f7fe1b2306f6ca4b8` |

Stdout (all three): `normal=0 throw=1 nested=1 catch=1 after=0 deprecated=0`

**Verdict: 支持** — The counter distinguishes normal-destruction (0) from unwinding (1) and is back to 0 after handlers; gcc=clang=ftlc byte-identical output (md5 d6b66fce2cafde4f7fe1b2306f6ca4b8).
