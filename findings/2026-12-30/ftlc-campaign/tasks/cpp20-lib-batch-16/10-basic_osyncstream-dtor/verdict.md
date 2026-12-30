# 10-basic_osyncstream-dtor — 支持

**Feature**: std::basic_osyncstream::~basic_osyncstream — P0053R7
**Why introduced**: P0053R7 规定 ~basic_osyncstream 调用 emit() 把未发出的内部缓冲转给 wrapped（异常被忽略）。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/~basic_osyncstream.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.overview.html Example 1

## 穿透性用例
- case.cpp: 作用域内写 'dtor-emitted' 不显式 emit：块内 out 为空，块结束（析构）后 out==dtor-emitted。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: before_dtor=[]|after_dtor=[dtor-emitted]|

**Verdict: 支持** — 三方 md5 2c95ed1a4213 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
