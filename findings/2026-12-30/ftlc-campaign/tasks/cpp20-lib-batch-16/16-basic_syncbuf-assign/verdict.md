# 16-basic_syncbuf-assign — 支持

**Feature**: std::basic_syncbuf::operator= — P0053R7
**Why introduced**: P0053R7 规定移动赋值：先 emit() 自身缓冲，再 move assign；rhs.get_wrapped()==nullptr；allocator 依 POCMA 传播。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf/operator=.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.assign.html

## 穿透性用例
- case.cpp: 移动构造 a→b 后 a.wrapped==nullptr、数据在 b，b.emit() 送出 hello；移动赋值 c=std::move(d) 先 emit c 的 'cc' 到 s1，d 解绑，c 持有 s2 的 'dd'。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: a_null=1 b.w=1 sb=[]|sb=[hello]|s1=[cc] d_null=1 c.w2=1|s2=[dd]|

**Verdict: 支持** — 三方 md5 b68f91ba50e6 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
