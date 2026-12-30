# 08-basic_osyncstream-ctor — 支持

**Feature**: std::basic_osyncstream::basic_osyncstream — P0053R7
**Why introduced**: P0053R7 规定 basic_osyncstream 构造：(streambuf*, Alloc), explicit(streambuf*), (basic_ostream&, Alloc), explicit(basic_ostream&), 移动构造（source get_wrapped()==nullptr）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/basic_osyncstream.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.cons.html

## 穿透性用例
- case.cpp: 从 ostringstream& 与 streambuf* 构造；移动构造后 source get_wrapped()==nullptr、目标 wrapped 指向原 buf 且数据随移动保留；rdbuf() 指向内部 syncbuf。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: rdbuf_nonnull=1 same_as_base=1|get_wrapped_eq_outbuf=1|rdbuf_wrapped_eq=1|sb_emit=1 out=[chunk]|good=1|before_dtor=[]|after_dtor=[dtor-emitted]|m1.wrapped_null=1 m2.w=1|o3=[mv]|o3b=[mvfrom_ostream]|

**Verdict: 支持** — 三方 md5 2c95ed1a4213 一致（ftlc 对 moved-from 使用发 -Wuse-after-move warning，gcc/clang 无）。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
