# 10-ctad-alias-templates — 判定: DIFF

**Feature 论文**: P1814R0

**引入动机与本地文档**: cppreference language/class_template_argument_deduction.html「Deduction for alias templates」+ compiler_support/20.html（P1814R0）；ISO [over.match.class.deduct] / [temp.deduct.guide]。引入动机：`template<class T> using A = B<T>; A a{1};` 也能做 CTAD。

正例 case.cpp（`AliasVec v(42)`、`AliasPtr p(&x)`、部分特化别名 `AliasPair ap{1.5, 2}` 推出 `Pair<double,int>`）：三方 cc=0、run_rc=0、stdout `42 7 2 1.5 3` md5 `661dbd2ec8d3f54210b713dd74d7e660`。
**反例 DIFF**：neg_deduction_guide_on_alias.cpp / repro_min.cpp —— 给别名模板写 deduct 指南 `template<class T> AV(T) -> AV<T>;`。gcc 16.2.0 cc=1（`expected initializer before '->'`，按 [temp.deduct.guide] deduction-guide 的 simple-template-id 必须是 class template 特化），clang 23.1.7 cc=1（`cannot specify deduction guide for alias template 'AV'`），ftlc 0.5.5 **cc=0** 并运行 rc=0。ISO 草案 [temp.deduct.guide]/1（/mnt/sda3/diabloforum/cxx-2026-12-02/temp.deduct.guide.html）：deduction-guide 的 simple-template-name 必须与 simple-template-id 的 template-name 相同，而别名模板不是类模板，故 ill-formed。查重见 dedup-search.txt（GitHub `alias deduction guide` total 0；'deduction guide' 命中的 #243关闭/#810/#1087/#1256 均无关）。

**判定：DIFF**（gcc=clang 拒绝给别名模板的 deduction guide，ftlc 接受；候选 bug，见 issue-draft.md）。
