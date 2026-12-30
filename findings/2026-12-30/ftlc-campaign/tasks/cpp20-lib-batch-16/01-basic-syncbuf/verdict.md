# 01-basic-syncbuf — 支持

**Feature**: std::basic_syncbuf — P0053R7
**Why introduced**: P0053R7 引入 <syncstream> 与 std::basic_syncbuf：把输出先攒进私有缓冲，再由 emit() 原子地整块转给 wrapped streambuf（析构时自动 emit），从而让多线程写同一流不交错。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_syncbuf.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/syncstream.syncbuf.html

## 穿透性用例
- case.cpp: wrapped stringbuf → sputn 后 emit() 前后 sb.str() 对比；emit 空缓冲返回 1；sputc 溢出路径；析构自动 emit；默认构造 get_wrapped()==nullptr 且 emit()==false；set_emit_on_sync(true)+pubsync()；get_allocator()==allocator<char>()；可 dynamic_cast 到 std::streambuf*。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: before_emit=[]|emit_ok=1 after=[abc]|emit_again=1|mid=[abc]|after_dtor=[abcZ]|default_wrapped_null=1 emit_null=0|after_sync=[xyz]|get_allocator_ok=1|sb_ok=1|

**Verdict: 支持** — 三方编译/运行/输出 md5 93d7fa4d8e08 完全一致；负例（拷贝构造 syncbuf）三方都 cc=1（r1_neg 探针）。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
