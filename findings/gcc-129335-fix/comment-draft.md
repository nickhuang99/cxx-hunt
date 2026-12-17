<!-- doc-class: normative -->
# Bugzilla c++/129335 评论草稿 —— DRAFT, NOT SUBMITTED —— **VOID（2026-12-17 操作员裁决撤回）**

> **状态：已撤回（VOID），不再投稿、不再使用。** 操作员 2026-12-17 裁决：验证别人的 patch
> （Richard Qin 的 129335 patch）只是内部 KPI，不属于 GCC 投稿成就的任何一档（成就只有：
> ①自己发现新 bug 提新 PR number 被确认；②fix 一个已 confirmed 的 PR number 发 gcc-patches 被合并）。
> 本文件留档仅作历史记录。原草稿依据：本机独立验证（源码 build gcc-15.3.0 + Richard Qin 2026-12-05 patch）。

## 标题/定位

Re: c++/129335 — `[14/15/16/17 Regression] ICE in tsubst_template_args with nested class template deduction and inherited constructors`

## 正文

I independently confirmed this ICE and verified the patch from the
2026-12-05 gcc-patches post (Richard Qin) on x86_64-pc-linux-gnu.

Environment: self-built GCC 15.3.0 (source build, not a distro package).

Before the patch, compiling the reporter's original testcase
(`g++.dg/cpp23/class-deduction-inherited11.C`, the 80-line regression
test attached to the patch) with `cc1plus` gives
`rc=4` and `internal compiler error: in tsubst, at cp/pt.cc`.

After applying the patch (`inherited_ctad_tweaks` takes `outer_args` and
substitutes it into `USING_DECL_SCOPE (ctor)` under
`processing_template_decl`; `ctor_deduction_guides_for` passes it), and
rebuilding `cc1plus`, the same testcase gives `rc=0` with zero ICE and
zero diagnostics.

Regression evidence (DejaGnu, patched cc1plus, x86_64):

```
make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"
-> 4766 PASS / 113 XFAIL / 16 UNSUPPORTED / 0 FAIL / 0 XPASS
   (all 245 test sources under g++.dg/cpp23/)
```

A per-file comparison of all 245 g++.dg/cpp23 tests between the
unpatched and patched `cc1plus` (`-fsyntax-only`) gives 0 differing
return codes (245/245 identical); the same pair detects the reporter's
testcase (rc=4 vs rc=0), so the null difference is a real null, not a
blind pair.

I have not submitted anything upstream myself; posting this is pending.
