<!-- doc-class: normative -->
# 12-19 笔记 01：新发现 —— clang 17+ 在 lambda 尾置返回类型里接受嵌套 lambda 捕获（[expr.prim.lambda.capture]/3 违反）

## 最小复现

```cpp
// c1.cpp —— 合法？按 [expr.prim.lambda.capture]/3 不是
int main(){
    auto f = [](int x) -> decltype([x]{ return x; }()) { return x; };
    return f(1);
}
```

```cpp
// d1.cpp —— 非 lambda 版本（函数尾置返回类型里同样捕获参数）
auto g(int x) -> decltype([x]{ return x; }()) { return x; }
int main(){ }
```

## 实测矩阵（2026-12-19 本机，全部 -std=c++20 -fsyntax-only）

| 编译器 | c1 | d1 |
|---|---|---|
| gcc 11.4 / 14.4 / 15.3 / 16.2 | rc=1（rejects）| rc=1（rejects）|
| clang 13.0.1 / 14.0.6 / 15.0.7 / 16.0.6 | rc=1（rejects）| rc=0（accepts）|
| clang 17.0.6 | **rc=0（accepts）** | **rc=1（rejects）** |
| clang 22.1.8 | rc=0 | rc=0 |
| clang 23.1.7 | rc=0 | rc=0 |

godbolt 复核（同一会话 CPU 现跑）：clang 13/14/15/16 → c1=1；clang 17.0.1/18.1.0 → c1=0, d1=1；
clang 19.1.0/20.1.0/21.1.0/21.1.8/22.1.0/22.1.6/23.1.0 → c1=0, d1=0。

**clang 17.0.1 与 18.1.0 两版出现方向反转**：从「拒绝 c1、接受 d1」变成「接受 c1、拒绝 d1」。
19.1.0 起两者都接受。

## 标准条文（本地草案 /mnt/sda3/diabloforum/cxx-2026-12-02/expr.prim.lambda.capture.html）

[expr.prim.lambda.capture]/3 逐字：
> A lambda-expression shall not have a capture-default or simple-capture in its lambda-introducer unless
> (3.1) its innermost enclosing scope is a block scope ([basic.scope.block]),
> (3.2) it appears within a default member initializer and its innermost enclosing scope is the corresponding class scope ([basic.scope.class]), or
> (3.3) it appears within a contract assertion and its innermost enclosing scope is the corresponding contract-assertion scope ([basic.scope.contract]).

[b] 的作用域定义（[basic.scope.lambda]）：「A lambda-expression E introduces a lambda scope that starts
immediately after the lambda-introducer of E and extends to the end of the compound-statement of E.」
[basic.scope.block]/1：block scope 只由 selection/iteration/expansion/substatement/handler/compound-statement
引入。函数体（function-body）里的 parameter-declaration-clause → trailing-return-type 位于**函数参数作用域**
而不是 block scope（[basic.scope.param]/1.1 说 parameter scope 延伸到 function-definition 结尾）。

因此 c1 里内层 lambda `[x]{...}` 的 innermost enclosing scope 是外层 lambda 的 lambda scope（非 block scope），
其外层 lambda 的 body `{ return x; }` 才是 block scope。按 3.1 条件不满足，内层 `[x]` 的 simple-capture 非法。
d1 同理（函数的 parameter scope 非 block scope）。
**clang 17/18 的部分接受与 clang 19+ 的全接受属 accepts-invalid**；gcc 4 家与 clang 13-16 的拒绝才是对的。
（gcc 的错误文案 "use of parameter outside function body" 与 PR117061 同族。）

## 查重（REST/GitHub API 实测 2026-12-19）

- GCC Bugzilla quicksearch/summary 搜 "lambda capture trailing return type" → 只有 PR78820（INVALID、
  `[j=0]()->decltype(j)` 那一类）与 109823/128490（ICE，不是本议题）。**无 accepted-invalid 的 GCC 报告**（GCC 也没这个行为）。
- llvm/llvm-project issue 搜：`"lambda-expression shall not have a capture-default"` 0 条；含
  "trailing return type" + "capture" 的开放 issue 里只到 #30736（closed，generalized capture 旧号）、
  #235529（参数默认实参里捕获）、#111840（noexcept 里 lambda 捕获，reporter 自己承认 invalid）、
  #180460（decltype((x)) 的类型/const 问题，已修 2026-02-17）。
- **无重复 issue**。相关历史提交：93d7002dc464（2022-02-06 首次实现 P2036R3）、836e610d9332（2022-04-14 revert）、
  之后重新落地。clang 17（2023-09）起行为变化与此相关。
  另注意 clang 源码 SemaLambda.cpp 注释仍写 C++11 p9 旧文
  「A lambda-expression whose smallest enclosing scope is a block scope is a local lambda expression;
   any other lambda expression shall not have a capture-default or simple-capture」——所以这条规则没被
  当作 dead letter。

## 结论与状态

- 这是一条 **clang accepts-invalid**（17.0.1–18.1.0 只接受 c1 型；19+ 两种都接受），方向是「该拒绝没拒绝」。
- **已提交上游**：https://github.com/llvm/llvm-project/issues/254375 （2026-12-19T02:37:49Z，open，0 comments，labels 暂无，body 2496 字节含完整矩阵；提交后回读确认矩阵文字在）。
- 另一条附带观察：同一现象在 gcc 上只报 `-Wtemplate-body` 里的 error，若只查 -Werror 会漏。
