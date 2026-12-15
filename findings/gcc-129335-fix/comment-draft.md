<!-- doc-class: normative -->
# Bugzilla c++/129335 评论草稿 —— DRAFT, NOT SUBMITTED

> **状态：草稿。未提交上游。** 等操作员授权后才发。
> 依据：本机独立验证（源码 build gcc-15.3.0 + Richard Qin 2026-12-05 patch）。
> 字数：见文末；行数可数。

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
