# 04-constrained-declarations — DIFF

**Feature**: Yet another approach for constrained declarations — P1141R2
**Why introduced / rule**: see verdict rationale below.

## Cases & matrix
```
case.cpp: MATRIX: gcc_cc=0 clang_cc=0 ftlc_cc=0 gcc_run=0 clang_run=0 ftlc_run=0 same_out=true out_md5=6032f306c66984d6c6c29a1352901115
neg_dup_signature.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
neg_false_member.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
neg_false_nontemplate.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=0 gcc_run=None clang_run=None ftlc_run=0 same_out=NA out_md5=NA
neg_nontemplate_member_false.cpp: MATRIX: gcc_cc=1 clang_cc=1 ftlc_cc=1 gcc_run=None clang_run=None ftlc_run=None same_out=NA out_md5=NA
min_nontemplate_requires.cpp: (see result.txt; gcc=clang reject, ftlc accept)
```

## Verdict: DIFF

C++20 [dcl.decl]/5 明确规定 requires-clause 只能出现在 templated function 上；gcc/clang 对任何 non-templated function 的 requires-clause 都是 error。ftlc 对成员函数 (probe_member_true) 报同错，但**对自由函数 non-templated requires-clause 接受**（04/neg_false_nontemplate.cpp: gcc/clang cc=1 ftlc cc=0 → min: diff/min_nontemplate_requires.cpp）；模板成员约束正例三方一致 md5 6032f30…。

### DIFF detail
- minimal repro: `min_nontemplate_requires.cpp`
- expected: gcc: error: constraints on a non-templated function (cc=1); clang: error: non-templated function cannot have a requires clause (cc=1)
- got: ftlc 0.5.5: cc=0, no diagnostic, binary runs rc=0; note: for non-templated MEMBER functions ftlc DOES emit "constraints on a non-templated function" (probe_member_true.cpp cc=1, matching), so the gap is free (namespace-scope) functions only.
- standard: ISO C++20 [dcl.decl]/5 "The optional requires-clause of an init-declarator or member-declarator shall not be present unless the declarator declares a templated function"; cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constraints.html (requires-clause on non-template function is an error); ISO local /mnt/sda3/diabloforum/cxx-2026-12-02/dcl.decl.general.html ([Example 1] void f1(int a) requires true; // error: non-templated function)
- dedup: see `dedup-search.txt` / `issue-draft.md`
