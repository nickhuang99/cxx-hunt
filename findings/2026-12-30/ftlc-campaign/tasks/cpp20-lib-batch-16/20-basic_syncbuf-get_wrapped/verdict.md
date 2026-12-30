# 20-basic_syncbuf-get_wrapped — 支持

**Feature**: std::basic_syncbuf::get_wrapped — P0053R7
**Why introduced**: P0053R7 规定 get_wrapped() 返回 wrapped（const noexcept），即构造时给的 streambuf*，默认构造/移动后为 nullptr。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/get_wrapped.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.members.html [syncstream.syncbuf.members]/6

## 穿透性用例
- case.cpp: get_wrapped() 与构造传入的 stringbuf* 相等；默认构造 get_wrapped()==nullptr；与 emit/get_allocator/dynamic_cast 一起验证。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: default_wrapped_null=1 emit_null=0|sb_ok=1|

**Verdict: 支持** — 三方 md5 93d7fa4d8e08 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
