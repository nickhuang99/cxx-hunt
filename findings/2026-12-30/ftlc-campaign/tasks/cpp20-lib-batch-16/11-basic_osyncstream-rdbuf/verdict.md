# 11-basic_osyncstream-rdbuf — 支持

**Feature**: std::basic_osyncstream::rdbuf — P0053R7
**Why introduced**: P0053R7 规定 rdbuf() 返回内部 basic_syncbuf*（const noexcept，隐藏 basic_ostream::rdbuf），让调用者直接触发 syncbuf 操作。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_osyncstream/rdbuf.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.osyncstream.overview.html

## 穿透性用例
- case.cpp: rdbuf() 非空且与 basic_ostream<char>::rdbuf()（转基类 streambuf*）同一对象；rdbuf()->get_wrapped()==out.rdbuf()；rdbuf()->emit() 直接送出缓冲。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: rdbuf_nonnull=1 same_as_base=1|rdbuf_wrapped_eq=1|sb_emit=1 out=[chunk]|

**Verdict: 支持** — 三方 md5 2c95ed1a4213 一致；返回类型 static_assert 检查见 s3 探针（ftlc 收，gcc/clang 拒因取成员函数指针写法差异，非标准问题，未列入 DIFF）。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
