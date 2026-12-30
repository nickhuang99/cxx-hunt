# 13-basic_osyncstream-emit — 支持

**Feature**: std::basic_osyncstream::emit — P0053R7
**Why introduced**: P0053R7 规定 emit() 按无格式化输出函数构造 sentry 后调 sb.emit()，失败时 setstate(badbit)。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/emit.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.members.html [syncstream.osyncstream.members]/1

## 穿透性用例
- case.cpp: 用一个 xsputn 总返回 0 的 FailBuf 使 sb.emit() 失败，检查 os.rdstate() 的位（ISO 要求 badbit=1 failbit=0）。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: rdstate=4 badbit=0 failbit=1|

**Verdict: 支持** — 实测三方一致 rdstate=4（failbit）——三者都偏离 ISO 文字的 badbit（libstdc++ 16.2.0 syncstream:290 也用 failbit）；ftlc 同 libstdc++ 行为且与 gcc/clang 一致，且同根因已报 OPEN #828（ftlc 0.4.28 时已报），不新开 issue。三方一致，判 支持。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
