# 17-basic_syncbuf-dtor — 支持

**Feature**: std::basic_syncbuf::~basic_syncbuf — P0053R7
**Why introduced**: P0053R7 规定 ~basic_syncbuf 调用 emit()（异常捕获忽略）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/~basic_syncbuf.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.cons.html [syncstream.syncbuf.cons]/7

## 穿透性用例
- case.cpp: 作用域内 syncbuf 写 'aa' 不显式 emit，出作用域后字符串缓冲收到；移动赋值后析构两对象各只 emit 自己的。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: after_move_assign got=[bb] x_null=1|after_emit got=[bbaa]|z_w=1 y_null=1|

**Verdict: 支持** — 三方 md5 dbe55130036c 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
