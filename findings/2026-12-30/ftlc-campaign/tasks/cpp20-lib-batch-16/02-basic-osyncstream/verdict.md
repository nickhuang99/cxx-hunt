# 02-basic-osyncstream — 支持

**Feature**: std::basic_osyncstream — P0053R7
**Why introduced**: P0053R7 在 basic_syncbuf 之上提供 basic_osyncstream（派生 basic_ostream），使 `osyncstream s(os); s << ...;` 块结束时整块原子写出，嵌套 osyncstream 时按块顺序不交错。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.overview.html

## 穿透性用例
- case.cpp: 块内写入途中外层 ostringstream 仍为空（缓冲未 emit）；块结束析构后整块出现；临时对象 `osyncstream(o2) << ...`；ISO Example 3 嵌套 osyncstream(b1.get_wrapped()) 产生 Goodbye, Planet!|Hello, World! 非交错顺序。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: inside=[]|after=[Hello, 42\n]|tmp=[tmp7\n]|nested=[Goodbye, Planet!\nHello, World!\n]|

**Verdict: 支持** — 三方 md5 8197a7889369 一致；默认构造 osyncstream 三方都拒（no matching constructor）。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
