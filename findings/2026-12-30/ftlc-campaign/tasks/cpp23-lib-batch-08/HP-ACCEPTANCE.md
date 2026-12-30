# HP 验收 · cpp23-lib-batch-08（task 01a2c583-f064-747f-972e-de73de58db7b）

- 20 成员：15 支持 + 5 DIFF
- HP 亲测（-std=c++23 -O0）：
  - vprint_unicode/repro_min.cpp → ftlc=1（undeclared vprint_unicode_buffered）、gcc 16.2.0=0 → 真 DIFF → **新 issue #1362**（覆盖 vprint_unicode_buffered 与 vprint_nonunicode_buffered 两个名字），godbolt https://godbolt.org/z/sbTTb9zT5
  - range_formatter/repro_min.cpp → ftlc=0（接受 NotFmt 与 const int）、gcc=1 → 真 DIFF → **新 issue #1363**，godbolt https://godbolt.org/z/3KTeccza7
  - stacktrace_entry/basic_stacktrace → ftlc 空栈（size 0）vs gcc nonempty=1 = 已知 #1239，no new issue（注：HP 用本机 g++ 单链时因 -lstdc++exp 未链会 link 失败，worker 的 cmd 带 -lstdc++exp 才是正确复现）
- 查重（API 现查）: vprint_unicode→1(#788 无关)/vprint_buffered→0；range_formatter constraint→0/const→1(#770 closed 无关)
- 结论：worker 交付真实；2 条新 issue（#1362/#1363），#1239 不重提。
