<!-- doc-class: normative -->
# 实测记录（evidence record）· 2026-12-14

> 措辞边界（操作员硬规则）：本文件**不判定任何 bug 成立与否**——认定权只属 GCC/LLVM 官方管理员。只做：①陈述本机真实编译结果；②逐字引用 ISO 条文；③如实抄录官方 status（本轮现 curl）。"上游说的"与"我测到的"分栏。所有编译器数字来自**本机源码构建**的二进制（gcc 11.4 系统包除外，已在表注明）；官方预编译版不用于测试。

## 一、C1 候选扫描（29 条，全部现 curl 官方 status）

扫描方式：GCC Bugzilla REST `rest/bug?summary=<关键词>&limit=N`，多关键词（accepts-invalid / rejects-valid / consteval lambda / static_assert / CTAD / concept requires / ICE lambda / deduction guide / SFINAE 等），id>110000 去重得 29 条。每条的官方 status 本轮逐条 `curl -s rest/bug/<id>` 现取，原始输出在 `bugzilla-status.tsv`。

status 分布：`NEW 8 / UNCONFIRMED 8 / ASSIGNED 3 / RESOLVED 10`（逐条见 TSV）。

**新发现 bug = 0**：29 条全部是上游已存在的报告，发现权归各原 reporter；我做的是筛选、拉原始 comment 用例、本机实测、条文核对。这与 12-13 口径一致，不虚报"找到 N 个 bug"。

## 二、C2 深挖的 4 条（每条四条件齐）

四条件：①可跑复现代码（examples/case-*.cpp）②四编译器矩阵（源码构建 gcc11/gcc16 + clang13/clang17）③ISO 条文逐字引用 ④官方 status 现 curl。统一条件 `-std=c++20 -pedantic-errors -fsyntax-only`，clang 显式 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`。

### case 116967 — `constinit` 只在非初始化声明上
```cpp
extern constinit int x;
int x;
```
本机实测：gcc-11.4.0 rc=0、gcc-16.2.0 rc=0（接受）；clang-13.0.1 rc=1、clang-17.0.6 rc=1（拒绝：`'constinit' specifier missing on initializing declaration of 'x'`）。
ISO `[dcl.constinit]/1` 逐字："The `constinit` specifier shall be applied only to a declaration of a variable with static or thread storage duration. **If the specifier is applied to any declaration of a variable, it shall be applied to the initializing declaration.** No diagnostic is required if no `constinit` declaration is reachable at the point of the initializing declaration."
官方 status（本轮现 curl）：**NEW**（2024-10-04）。reporter 引用的正是这条 `[dcl.constinit]/1.sentence-2`；本文件只陈述实测与原文，不判定。

### case 124600 — 函数类型 pack expansion 带 noexcept
```cpp
template <class... Fns> struct var_fun_test;
template <class... Ret, class... Arg, bool... Noexcept>
struct var_fun_test<Ret(Arg) noexcept(Noexcept)...> {};
int main() { auto c = var_fun_test<void(int), void(int) noexcept>(); }
```
本机实测：gcc-11.4.0 rc=1、gcc-16.2.0 rc=1（拒绝：`parameter packs not expanded with '...'`）；clang-13.0.1 rc=0、clang-17.0.6 rc=0（接受）。方向与 116967 相反（gcc 拒、clang 接受）。
ISO 相关：`[temp.variadic]`（pack expansion 语法 `pattern...`）与 `[temp.deduct.type]`（偏特化推导）。reporter 陈述 clang 接受、gcc 拒绝；本文件不判定哪边符合标准。
官方 status（本轮现 curl）：**UNCONFIRMED**（2026-03-21）。

### case 119247 — lambda 形参作 NTTP 经别名
```cpp
template<typename> struct array;
template<auto variable> using get_type = decltype(variable);
void foo() { auto lambda{[](auto variable){ using alias = array<get_type<variable>>; }}; lambda(int{}); }
```
本机实测：gcc-11.4.0 rc=0、gcc-16.2.0 rc=0（接受）；clang-13.0.1 rc=1、clang-17.0.6 rc=1（拒绝：`non-type template argument is not a constant expression`）。
ISO 相关：`[temp.arg.nontype]`（NTTP 的常量表达式要求）、`[expr.const]`（constant expression 定义）。reporter 自己在 comment 里更正过初判；本文件只抄实测与条文位置。
官方 status（本轮现 curl）：**NEW**（2025-03-12）。

### case 129335 — 嵌套成员模板推导指南（版本回归）
```cpp
template<class T, int N> struct Span {};
template<class T, int M> struct Ref {};
template<class T, int N, class R> struct Base { Base(Span<T,N>) {} };
template<int M> struct Outer {
  template<class T, int N> struct Io : Base<T,N,Ref<T,M>> { using Base<T,N,Ref<T,M>>::Base; };
  template<class T, int N> Io(Span<T,N>) -> Io<T,N>;
};
int main() { Outer<1>::Io<int,2> x{Span<int,2>{}}; (void)x; }
```
本机实测：gcc-11.4.0 rc=1（拒绝：deduction guide 相关诊断）、gcc-16.2.0 rc=0、clang-13.0.1 rc=0、clang-17.0.6 rc=0。reporter 称 GCC 13.4 通过、14.1+ 起在 C++23/26 失败——本机 gcc11 拒而 gcc16 接受，与 reporter 描述不完全一致（可能因为我用 C++20 而非其 C++23，或简化用例与原始有差异），此点为**我方实测与上游陈述的分歧**，如实标注。
官方 status（本轮现 curl）：**NEW**（2026-12-05）。

## 三、口径（以官方 status 为准，本轮现 curl）

```
C1 扫候选 = 29（id>110000 去重）
其中本批 4 条深挖的官方 status：NEW=3（116967/119247/129335）、UNCONFIRMED=1（124600）
29 条整体分布：NEW 8 / UNCONFIRMED 8 / ASSIGNED 3 / RESOLVED 10
新发现 bug = 0（全部为上游已存在报告，发现权归原 reporter）
```

## 四、五条硬规则自查

1. 判定权只在官方管理员：**是**（本文件不写任何"成立/错误"结论，只陈述实测+条文+status）
2. 不许写"证明 gcc 错误"：**是**（grep 判定书类措辞 = 0，见回执）
3. 加 comment 必须有可跑复现代码：**是**（未提任何 comment；4 条均有可跑 cpp）
4. 可指对方引错条文但不下"bug 不成立"结论：**是**（129335 的"我方实测与上游陈述不一致"只标事实，不下结论）
5. 别人能预测的别重复做：**是**（29 条先按 status/日期筛，只对 4 条有明确分歧方向的拉 comment + 实测）
