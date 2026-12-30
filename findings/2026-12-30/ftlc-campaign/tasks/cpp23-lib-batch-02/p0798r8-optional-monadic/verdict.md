# p0798r8-optional-monadic — Monadic operations for std::optional (P0798R8)

**判定：支持**

- **规范**：cppreference `utility/optional/and_then.html`, `transform.html`, `or_else.html`；P0798R8。
- **为什么引入**：让 optional 链式处理（and_then/transform/or_else）而不写 if-else 嵌套。
- **正例**：case.cpp：and_then/transform/or_else 链、空 optional 短路、value_or；三方 cc=0 run_rc=0 md5 b2acc830b7444f2683df2ef153699da7 一致（'r=9 f=8 g=5 z=99 n_has=0 lv=50 lv0=-1'）。
- **边界/负例**：空 optional 的 and_then/transform 不调用回调（输出 n_has=0、无副作用），三方一致。
- **FTM**：`__cpp_lib_optional`：ftlc=201606L，gcc=202110L，clang=202110L → 与已知 #701（15 个宏值旧）同族，**不另报**。功能本身实测可用。
- **结论**：支持 — 功能支持；__cpp_lib_optional=201606L(ftlc) vs 202110L(gcc/clang) 属 #701。
