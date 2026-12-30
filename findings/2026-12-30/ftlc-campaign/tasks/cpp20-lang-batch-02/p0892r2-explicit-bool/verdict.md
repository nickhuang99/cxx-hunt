# p0892r2-explicit-bool — 判定: DIFF

**feature**: explicit(bool) (FTM)*
**paper**: P0892R2

**特性**：P0892R2「explicit(bool)」（C++20；FTM `__cpp_conditional_explicit` 201806L）。**为什么引入**：构造/转换运算符可按常量表达式条件决定是否 explicit（cppreference `language/explicit.html`）。

**正例 case.cpp**：`explicit(true)/explicit(false)`、`explicit(sizeof(T)>2)` 模板构造、`explicit(is_same_v<T,int>)` 转换运算符，并打印 `__cpp_conditional_explicit` — 三方 cc=0 run=0，输出 `1 1 0 1 1 7 1 1|201806`（md5 43aa8c507ebd7f90bf22085d008be9de）一致。

**反例 neg_nonconst.cpp**（`explicit(n)` 中 n 是非 const 全局变量，不是常量表达式）：gcc 16.2.0 cc=1（`the value of 'n' is not usable in a constant expression`）；clang 23.1.7 cc=1（`explicit specifier argument is not a constant expression`）；**ftlc cc=0 接受**。

**查重**：GitHub search `explicit specifier constant expression` → 仅 #701（无关 FTM）；`explicit bool` 47 条逐条标题检查无不符项；本团队 #1211-#1263 无重复。见 `issue-draft.md`。

**判定：DIFF**（反例 gcc=clang 拒，ftlc 接受 → 候选 bug）。
