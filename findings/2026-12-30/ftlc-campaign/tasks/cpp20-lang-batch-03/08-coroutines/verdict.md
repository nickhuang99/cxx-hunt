# 08-coroutines — DIFF

**Feature**: Coroutines (FTM)* (FTM)* — P0912R5LWG3393
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=e3782605a24dcaec2c0ca98dc6b129e7
neg_missing_header.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=0 same_out=NA out_md5=NA
```

## Verdict: DIFF

P0912R5 coroutines：co_yield/co_return/coroutine_handle/awaitable 结构三方 cc=0 同输出 md5 e378260…；另误用 neg_missing_header.cpp（<coroutine> 未 include <exception> 却 call std::terminate()）gcc/clang 拒 cc=1，ftlc 收 cc=0（ftlc 头文件泄漏/放宽 std 名字查找），记为 note 家族次要观察。

### DIFF detail (missing-header name lookup)
- minimal repro: `min_missing_terminate.cpp`
- expected: gcc 16.2.0: error: 'terminate' is not a member of 'std' (cc=1); clang 23.1.7: error: no member named 'terminate' in namespace 'std' (cc=1)
- got: ftlc 0.5.5: cc=0, no diagnostic, runs rc=0
- standard: ISO C++20 [using.headers]/3 + [basic.lookup] (std::terminate declared in <exception>; <coroutine> does not declare it in libstdc++). gcc/clang diagnose std::terminate declared by no included header; ftlc resolves it without any include.
- dedup: see dedup-search.txt / issue-draft.md
- note: the positive coroutine feature (case.cpp) agrees three-way md5 e3782605a24dcaec2c0ca98dc6b129e7; this DIFF is about the library-name lookup leniency, not coroutine machinery itself. (08/neg_missing_header.cpp is the same defect seen through unhandled_exception().)
