# 15-basic_syncbuf-ctor — 支持

**Feature**: std::basic_syncbuf::basic_syncbuf — P0053R7
**Why introduced**: P0053R7 规定构造函数：默认（wrapped=nullptr）、explicit(streambuf*)、(streambuf*, const Allocator&)、移动构造（other.get_wrapped()==nullptr，缓冲随移动转移）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/basic_syncbuf.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.cons.html

## 穿透性用例
- case.cpp: 自定义分配器 A<char> 构造 syncbuf(&sb, a1)；wrapped 正确；移动赋值/移动构造后 source get_wrapped()==nullptr、目标持有原 wrapped。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: alloc_w=1|after_move_assign got=[bb] x_null=1|after_emit got=[bbaa]|z_w=1 y_null=1|

**Verdict: 支持** — 三方 md5 dbe55130036c 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
