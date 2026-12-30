# cpp11-batch-03 — FTLC C++11 batch-03（rows 23-32，10 个语言/库特性）

标准：`-std=c++11 -O0` 三方（ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7）；
沙盒 `/tmp/ftlc-worker-vJ622m`；每个 feature 目录：`case.cpp`（穿透用例）+ `cmd.txt` + `result.txt`（三方矩阵）+ `verdict.md`（判定）。
`batch-result.tsv`：10 行 9 列无表头（feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note）。

结果：7 支持、3 DIFF（其中 1 条 known #1238 不重提 issue）。

| feature dir | verdict | 摘要 |
|---|---|---|
| n2535-inline-namespaces | 支持 | v1 inline namespace 传播/限定/ADL/重开三方逐字节一致（md5 921e3b85…） |
| n2540-inheriting-constructors | 支持 | using Base::Base 继承 ctor + 默认实参 + 派生 NSDMI；FTM 200802L 属 #701 |
| n2541-trailing-return-types | DIFF | 正例一致；`int b() -> int`（非 auto）gcc=clang 拒、ftlc 接受 → issue-draft.md |
| n2544-unrestricted-unions | DIFF | 正例一致；`union U{int i; std::string s;}` 的默认析构被删（[class.dtor]/5），ftlc 接受 → issue-draft.md |
| n2242-n2555-variadic-templates | 支持 | sizeof.../包展开/递归/模板模板参数三方一致；FTM 200704L 三方同 |
| n2634-expression-sfinae | 支持 | decltype 表达式的 SFINAE 回退（函数重载 + 偏特化 void_t 型）三方一致 |
| n2657-local-unnamed-types | 支持 | 局部 struct/lambda/匿名 enum 作模板参数三方一致 |
| n2659-thread-local-storage | 支持 | thread_local 初值/线程隔离/动态 ctor+dtor/地址不同 三方一致 |
| n2660-magic-statics | 支持 | 并发局部 static 只初始化一次 + 异常重试 + 模板 static 三方一致；FTM 200806L 同 |
| n2670-gc-leak-detection | DIFF (known #1238) | gcc=clang 接受 6 个 [util.dynamic.safety] 符号，ftlc cc=1 undeclared → 已报 #1238，不重提 |
