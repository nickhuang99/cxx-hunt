# 01-assume_aligned — KNOWN duplicate of #1300 (no new issue)

**Status**: NOT a new issue — duplicate of open **#1300**
「C++20: std::assume_aligned accepts a non-power-of-two N (missing Mandates check, [ptr.align])」
(nickhuang99, 2026-12-30T04:03:34Z, https://github.com/rysana-os/ftlc/issues/1300).

Same defect, same repro (`std::assume_aligned<3>(&x)`), same three-way table as the batch's
`assume_aligned_nonpow2.cpp` probe (gcc 16.2.0 / clang 23.1.7 reject with `static assertion failed:
has_single_bit(3UL)`, ftlc 0.5.5 cc=0 — `assume_aligned_nonpow2.cpp` 输出 `1`，`repro_min.cpp` 退出 0；
root cause `src/rt/prelude/memory.hpp:901` is a plain `return p;`).

Per the campaign rule (DIFF 须先 GitHub 查重; known 不重报), no new issue is drafted here.
