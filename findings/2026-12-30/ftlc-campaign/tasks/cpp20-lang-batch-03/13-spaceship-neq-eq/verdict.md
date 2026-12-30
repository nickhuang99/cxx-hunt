# 13-spaceship-neq-eq — 支持

**Feature**: <=> != == — P1185R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=a025fcb7ab4d670402d0dfc0365a5651
```

## Verdict: 支持

P1185R2 <=> != ==：默认 operator<=> 合成 ==/!=、用户 <=> + 默认 ==、显式 == 三种组合三方 cc=0 同输出 md5 a025fcb…。
