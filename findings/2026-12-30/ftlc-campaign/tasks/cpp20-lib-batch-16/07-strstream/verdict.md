# 07-strstream — ftlc-unsupported

**Feature**: std::strstream (deprecated C++98, removed C++26) — P2867R2 / C++98 [depr.str.strstreams]
**Why introduced**: strstream 是 C++98 数组流（deprecated since C++98，P2867R2 于 C++26 移除）；C++20 仍应提供（deprecated）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/strstream.html; ISO [depr.str.strstreams]; ftlc docs/differences.md:89 'No C++98 binders or <strstream>'

## 穿透性用例
- case.cpp: `#include <strstream>` + std::strstream(buf, size) << 42 << std::ends。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 1/NA | false |

Stdout: gcc/clang cc=0 run=0 stdout empty; ftlc cc=1 "error: use of undeclared identifier 'strstream'"

**Verdict: ftlc-unsupported** — ftlc 文档化不支持（docs/differences.md: 'No C++98 binders or <strstream>'；preprocess.cpp:2740 __has_include(<strstream>)=0）：-std=c++20 下 ftlc 拒而 gcc/clang（libstdc++ backward/strstream）接受。记 ftlc-unsupported（documented），不是 bug。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
