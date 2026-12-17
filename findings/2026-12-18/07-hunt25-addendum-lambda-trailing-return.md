<!-- doc-class: normative -->
# 12-18 笔记 07（补遗）：hunt25 又跑 25 例 × 8 = 200 格，三处分歧的查重结论

## 1. `a001`：lambda 尾置返回类型里再放带捕获 lambda（GCC 4 家拒 / clang 17+ 接受 / clang13 拒）

```
int main(){ auto f=[](int x) -> decltype([x]{ return x; }()) { return x; }; return f(1); }
```
- gcc 11/14/15/16：rc=1 `error: use of parameter outside function body before ';' token`
- clang 13：rc=1（同样拒绝）；clang 17/22/23：rc=0 接受
- `-pedantic-errors` 不改变 gcc 的 rc=1（它本来就是 error）。
- 查重：Bugzilla summary 搜 "use of parameter outside function body" 命中 3 条（60361 FIXED、
  86716 INVALID、**117061 INVALID**）。PR117061 的 reporter 贴的正是同族 `noexcept(noexcept([&x]{x;}))`
  与 `requires(requires{[x]{x;}})` 的用例，讨论里他自己按 [expr.prim.lambda.capture]/3（capture 要求
  最内层外层作用域是 block scope）承认那两例「probably invalid」。
- 我的 a001 与 117061 的差别：lambda 的尾置返回类型仍在 `main` 的 block scope 里（参数 x 在尾置
  返回类型里可见），不属于「noexcept/requires 在块作用域外」那一类。故**不能引用 117061 来否定它**，
  但也没有找到直接对应的 bug；8 家里 3 家（gcc 全 4 + clang13 vs clang17/22/23）分歧，且 clang
  自己在 17 前后改了行为 —— 按纪律记为「**待复核候选**，未提报」，需要查 clang 的改动 commit
  与 [expr.prim.lambda.capture]/3 的正式适用范围后再决定能否报。

## 2. `a019`：`template<class T> using L = decltype([]{});` 同一实例两次 `!__is_same(L<int>,L<int>)` 断言

GCC 4 家 rc=1（判同，断言失败）vs clang 4 家 rc=0（判异，断言成立）—— 与 03 号笔记 d15 完全同一件事
（CWG 2794 标准空白），不重复讨论；已在 #123414 有 zygoloid 回复认为 clang 行为一致。**不提**。

## 3. `a023`：用 lambda 表达式当基类 `struct D: decltype([]{ struct X: B{}; return X{}; }){ }`

GCC 4 家 rc=1 `error: types may not be defined in 'decltype' expressions`；clang 4 家 rc=0。
查本地标准未见「decltype 操作数里不得定义类型」的明文（[dcl.type.decltype]/1 只说操作数是
unevaluated operand），但 117061 与「[expr.context] unevaluated operand 中不得定义类型」常被编译
器按此实现。**记「待复核」，不提报。**

## 4. 结论

hunt25 补跑 25 例、200 格，分歧 3 格：1 格是已定的 CWG 2794 空白，2 格标注「待复核候选」，
今日仍**无新增可提报 bug**。到此今日共 16 份 TSV、2368 格（2168 + 200），全部落在
`evidence/` 下，可逐格复算。
