# 03-flush_emit — DIFF

**Feature**: std::flush_emit — P0053R7
**Why introduced**: P0053R7 规定 std::flush_emit 操纵符：先 os.flush()，若 os.rdbuf() 指向 basic_syncbuf 则按无格式化输出函数构造 sentry 后调用 buf->emit()，失败置 badbit。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/flush_emit.html; ISO /mnt/sda3/diabloforum/cxx-2026-12-02/ostream.manip.html [ostream.manip]/12

## 穿透性用例
- case.cpp: osyncstream 中 `os << std::flush_emit` 立即把 part1 送出；普通 ostringstream 无副作用；wrapped==nullptr 的 syncbuf 上置 badbit。min_flush_emit_sentry.cpp（DIFF 最小复现）: 流先 setstate(badbit) 再 `os << std::flush_emit`——ISO 要求 sentry 构造失败时不调 buf->emit()，gcc/clang out=[]，ftlc out=[abc]。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_flush_emit_sentry.cpp | 0/0 | 0/0 | 0/0 | false |

Stdout: case.cpp 三方: after_flush_emit=[part1]|end=[part1part2]|plain=[xy] good=1|nullbuf_bad=1; min_flush_emit_sentry: gcc/clang out=[] rdstate=5, ftlc out=[abc] rdstate=5

**Verdict: DIFF** — DIFF：flush_emit 未按 [ostream.manip]/12 走 sentry 门控（ftlc prelude streambuf.hpp:123 直接 b->emit()，既不查 rdstate 也不构造 sentry），流已失效仍向 wrapped 输出；新候选，见 issue-draft.md + dedup-search.txt。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
