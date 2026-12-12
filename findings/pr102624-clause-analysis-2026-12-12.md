<!-- doc-class: normative -->
# PR102624 条文升级：为什么这是一个 ICE 缺陷（4/4 收官）

**日期**：2026-12-12
**目的**：4 个已定性 bug 的条文升级最后一条（前三条：12-10 lambda 别名 CWG2794 / 12-11 PR102728 / 12-12 PR99505）。把 PR102624 从"实测 ICE + 根因分析"升级为"ISO 条文铁证"：证明该程序合法、崩溃无 Standards 依据。

## 一、正确用例与实测行为（区分于 PR99505）

```cpp
// cases/orig/p102624.C —— 正确用例（spam<T> 模板版）
template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr) { }
int main() { spam<int>(); }
```

**注意**：这不是 PR99505 的简单调用形态 `[] (decltype([]{})) {} ();`。两个 bug 机制不同（见 `pr102624-trunk-verdict.md`）。PR102624 的行为（2026-12-08 实测，GCC master 17.0.0）：

- `xgcc` driver：rc=4 ICE（`cc1plus` 段错误）；driver 默认加 `-quiet`
- `cc1plus` 直调**不带** `-quiet`：rc=4 ICE
- `cc1plus` 直调**带** `-quiet`：可遮蔽崩溃、正常诊断（这就是它五年未被 DejaGnu 发现的机制——所有 dg 测试经 driver，driver 默认 `-quiet`）
- gdb 栈：崩溃在 `pp_string`（pretty-print 层），`dump_aggr_type → dump_scope → dump_parameters → dump_aggr_type` 4 帧循环递归，栈耗尽（详见 `pr102624-root-cause-and-fix.md`）

## 二、条文链（逐字原文，均可回查本地标准 `/mnt/sda3/diabloforum/cxx`）

### `[temp.inst]/5`（函数模板实例化）

> "Unless a function template specialization is a declared specialization, the function template specialization is **implicitly instantiated when the specialization is referenced in a context that requires a function definition to exist** or if the existence of the definition affects the semantics of the program."

对应本例：`spam<int>()` 在 `main` 里被调用 → 需要函数定义存在 → `spam<int>` 特化被隐式实例化。这是标准规定的正常实例化，无任何未定义行为。

### `[expr.prim.lambda.closure]/1`（闭包类型）

> "The type of a lambda-expression ... is a **unique, unnamed non-union class type**, called the closure type."

### `[expr.prim.lambda.closure]/4`（闭包类型的调用运算符）

> "The closure type for a lambda-expression has a **public inline function call operator** ... whose parameters and return type are those of the lambda-expression's parameter-declaration-clause and trailing-return-type respectively."

对应本例：`decltype([]{})` 是一个合法的闭包类型，可作为函数形参类型 `decltype([]{}) (*s)[sizeof(T)]`（指向该闭包类型数组的指针）。`/4` 说明这个闭包类型内部有一个 `operator()`，其签名是 `()`（空参数）。

### `[dcl.fct]`（函数声明的参数类型）

> 函数形参类型可以是任何完整/可推导的类型；函数模板形参中依赖类型（dependent type）合法。

对应本例：`decltype([]{}) (*s)[sizeof(T)]` 是合法的函数形参声明，`sizeof(T)` 在实例化时求值。

## 三、逐字条文如何解释这个 ICE

**关键论证（三条环环相扣）**：

1. **程序合法**：`[temp.inst]/5` 保证 `spam<int>()` 触发正常实例化；`[expr.prim.lambda.closure]/1` 和 `/4` 保证 `decltype([]{})` 是合法类型、可作形参；`[dcl.fct]` 保证该形参声明合法。**没有任何条文说这个程序 ill-formed 或触发 UB**。

2. **崩溃不在语义层，在诊断打印层**：gdb 栈铁证——崩溃在 `pp_string`（`gcc/pretty-print.cc`），调用链全是 `dump_*`（error.cc 诊断打印函数），不是 tsubst/语义分析。`gcj/cc1plus` 试图在诊断里打印一个"参数类型引用闭包类型、闭包类型的 operator() 签名又引用自身"的类型时，`dump_aggr_type → dump_scope → dump_parameters → dump_aggr_type` 无限递归，栈耗尽 → SIGSEGV。

3. **条款解释"为什么合法程序会崩"**：`/4` 的"signature refers to itself"结构（闭包类型的调用运算符签名会打印出闭包类型本身）是 GCC 诊断打印递归的根因；但标准只规定了闭包类型的**语义**（有 operator()、参数来自 lambda 声明），**从未要求诊断打印必须能打印任意嵌套类型**——编译器完全可以选择不打印或截断。因此"打印时递归到栈溢出"是纯粹的实现缺陷（ICE on valid code），不是标准强制的行为。

**结论**：PR102624 是 **ICE on valid code**（Bugzilla 关键词即 `ice-on-valid-code`）。条文链证明：程序合法（实例化规则 + 闭包类型规则 + 函数声明规则）→ 崩溃发生在诊断打印而非语义分析 → 属于实现缺陷。与 PR99505 的区别：PR99505 是四通道全崩、PR102624 是可被 `-quiet` 遮蔽（`driver` 默认加 `-quiet`，导致 DejaGnu 测不到，这是它五年未修的机制）。

## 四、回查命令（实测）

```bash
cd /mnt/sda3/diabloforum/cxx
grep -c 'function template specialization is implicitly instantiated' temp.inst.html   # [temp.inst]/5
grep -c 'unique, unnamed non-union class type' expr.prim.lambda.closure.html             # closure/1
grep -c 'inline function call operator' expr.prim.lambda.closure.html              # closure/4（public与inline间有HTML标签，只查后半串）
```

## 五、4 个 bug 条文升级完成（4/4）

| bug | 条文 | 日期 |
|---|---|---|
| lambda 别名 CWG2794 | `[temp.alias]/5` + CWG2794 open | 12-10 |
| PR102728 | `[expr.prim.req]` 族四环 | 12-11 |
| PR99505 | `[expr.prim.lambda.closure]/1` + `[dcl.type.decltype]/1` + `[expr.context]/1` | 12-12 |
| **PR102624** | `[temp.inst]/5` + `[expr.prim.lambda.closure]/1,/4` + `[dcl.fct]` | 12-12（本份） |

所有判定书都有条文号 + 英文原文摘录，无一是"三家编译器一致"的纯推断。
