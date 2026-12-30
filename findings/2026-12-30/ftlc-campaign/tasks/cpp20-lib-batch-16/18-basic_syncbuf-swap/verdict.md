# 18-basic_syncbuf-swap — 支持

**Feature**: std::basic_syncbuf::swap (member + non-member) — P0053R7
**Why introduced**: P0053R7 规定 swap 交换 wrapped/缓冲/emit-on-sync 等状态（若 POCS 为 false 则要求分配器相等）；非成员 std::swap 等价于 a.swap(b)。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/swap.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.assign.html [syncstream.syncbuf.assign]/5-6

## 穿透性用例
- case.cpp: x(&sb1,'xx'), y(&sb2,'yy') 后 x.swap(y)：wrapped 互换，各自 emit 到自己现在的 wrapped；std::swap(z, x) 非成员互换后 z.wrapped==&sb1。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: x.w=1 y.w=1|sb1=[xx] sb2=[yy]|z.w=0 x.w_null=1|sb1=[xx]|

**Verdict: 支持** — 三方 md5 2da104bfd03d 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
