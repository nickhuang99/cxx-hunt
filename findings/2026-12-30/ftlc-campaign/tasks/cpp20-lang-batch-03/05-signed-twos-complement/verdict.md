# 05-signed-twos-complement — 支持

**Feature**: Signed integers are two's complement — P1236R1
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=0cc7123b3358c7bd381461defa5a8174
```

## Verdict: 支持

P1236R1 two's complement：static_assert 有符号位表示/负右移/回绕/类型极限三方一致，输出 md5 0cc7123…；无独立负例（标准保证）。
