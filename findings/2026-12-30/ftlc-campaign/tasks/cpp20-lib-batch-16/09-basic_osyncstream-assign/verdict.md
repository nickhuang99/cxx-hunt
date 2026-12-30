# 09-basic_osyncstream-assign — 支持

**Feature**: std::basic_osyncstream::operator= — P0053R7
**Why introduced**: P0053R7 规定 osyncstream 的移动赋值 noexcept(false)：先赋值基类再移动赋值内部 syncbuf，rhs 被解绑（get_wrapped()==nullptr），之后析构不输出。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/operator=.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.cons.html

## 穿透性用例
- case.cpp: 两个 osyncstream 各写 'A'/'B'；b = std::move(a) 后 a.get_wrapped()==nullptr，b 继续写 'C' 并 emit → o1 收到 AC，o2 保持 [B]。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: after_assign o1=[] o2=[B] a.wrapped_null=1|o1=[AC] o2=[B] b.good=1|

**Verdict: 支持** — 三方 md5 5fffc2747a32 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
