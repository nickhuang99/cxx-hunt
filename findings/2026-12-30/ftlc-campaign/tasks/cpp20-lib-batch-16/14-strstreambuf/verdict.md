# 14-strstreambuf — ftlc-unsupported

**Feature**: std::strstreambuf (deprecated C++98, removed C++26) — P2867R2 / C++98 [depr.str.strstreambuf]
**Why introduced**: strstreambuf 是 C++98 的数组 streambuf 实现（deprecated C++98，P2867R2 于 C++26 移除）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/strstreambuf.html; ISO [depr.str.strstreambuf]; ftlc docs/differences.md:89

## 穿透性用例
- case.cpp: `#include <strstream>` + std::strstreambuf sb; return sb.pcount();

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 1/NA | false |

Stdout: gcc/clang cc=0 run=0; ftlc cc=1 "error: use of undeclared identifier 'strstreambuf'"

**Verdict: ftlc-unsupported** — ftlc 文档化不支持 <strstream>（docs/differences.md: 'No C++98 binders or <strstream>'）；记 ftlc-unsupported（documented），非 bug。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
