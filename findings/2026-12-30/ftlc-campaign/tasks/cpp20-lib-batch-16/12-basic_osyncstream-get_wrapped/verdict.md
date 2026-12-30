# 12-basic_osyncstream-get_wrapped — 支持

**Feature**: std::basic_osyncstream::get_wrapped — P0053R7
**Why introduced**: P0053R7 规定 get_wrapped() 返回 sb.get_wrapped()（最终目标 streambuf*，const noexcept），用于再套一层 osyncstream。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/get_wrapped.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.members.html [syncstream.osyncstream.members]/4

## 穿透性用例
- case.cpp: get_wrapped()==out.rdbuf()；移动构造后 source.get_wrapped()==nullptr；ISO Example 3 用 b1.get_wrapped() 重新包一层 osyncstream 输出不交错。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: get_wrapped_eq_outbuf=1|m1.wrapped_null=1 m2.w=1|nested 顺序见 02

**Verdict: 支持** — 三方 md5 2c95ed1a4213 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
