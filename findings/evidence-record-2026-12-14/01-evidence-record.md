<!-- doc-class: normative -->
# 实测记录（evidence record）· 2026-12-14

> 措辞边界（操作员硬规则）：本文件**不判定任何 bug 成立与否**——认定权只属 GCC/LLVM 官方管理员。只做：①陈述本机真实编译结果；②逐字引用 ISO 条文；③如实抄录官方 status（本轮现 curl）。"上游说的"与"我测到的"分栏。所有编译器数字来自本机源码构建的二进制（gcc 11.4 系统包除外）；官方预编译版不用于测试。

## 一、C1 候选扫描（30 条，全部现 curl 官方 status）

扫描方式：GCC Bugzilla REST `rest/bug?summary=<关键词>&limit=N`，多关键词（accepts-invalid / rejects-valid / consteval lambda / static_assert / CTAD / concept requires / ICE lambda / deduction guide / SFINAE 等），id>110000 去重得 30 条。每条官方 status 本轮逐条 `curl -s rest/bug/<id>` 现取，原始输出在 bugzilla-status.tsv。

status 分布：NEW 8 / UNCONFIRMED 8 / ASSIGNED 3 / RESOLVED 11（逐条见 TSV；早先误写 10，已按 TSV 实测改 11）。

**新发现 bug = 0**：30 条全部是上游已存在的报告，发现权归各原 reporter；我做的是筛选、拉原始 comment 用例、本机实测、条文核对，不虚报"找到 N 个 bug"。

## 二、C2 深挖的 4 条（每条四条件齐）

四条件：①可跑复现代码（examples/case-*.cpp）②四编译器矩阵（源码构建 gcc11/gcc16 + clang13/clang17）③ISO 条文逐字引用 ④官方 status 现 curl。统一条件 `-std=c++20 -pedantic-errors -fsyntax-only`，clang 显式 GCC11 头路径。

### case 116967 — constinit 只在非初始化声明上
```cpp
extern constinit int x;
int x;
```
本机实测：gcc-11.4.0 rc=0、gcc-16.2.0 rc=0（接受）；clang-13.0.1 rc=1、clang-17.0.6 rc=1（拒绝："'constinit' specifier missing on initializing declaration of 'x'"）。
ISO [dcl.constinit]/1 逐字："The constinit specifier shall be applied only to a declaration of a variable with static or thread storage duration. **If the specifier is applied to any declaration of a variable, it shall be applied to the initializing declaration.**"
官方 status（现 curl）：NEW（2024-10-04）。reporter 引的正是此条；本文件只陈述实测与原文，不判定。

### case 124600 — 函数类型 pack expansion 带 noexcept
```cpp
template <class... Fns> struct var_fun_test;
template <class... Ret, class... Arg, bool... Noexcept>
struct var_fun_test<Ret(Arg) noexcept(Noexcept)...> {};
int main() { auto c = var_fun_test<void(int), void(int) noexcept>(); }
```
本机实测：gcc-11.4.0 rc=1、gcc-16.2.0 rc=1（拒绝："parameter packs not expanded with '...'"）；clang-13.0.1 rc=0、clang-17.0.6 rc=0（接受）。方向与 116967 相反。
ISO 相关：[temp.variadic]（pack expansion 语法）、[temp.deduct.type]（偏特化推导）。reporter 陈述 clang 接受、gcc 拒绝；本文件不判定哪边符合标准。
官方 status（现 curl）：UNCONFIRMED（2026-03-21）。

### case 119247 — lambda 形参作 NTTP 经别名
```cpp
template<typename> struct array;
template<auto variable> using get_type = decltype(variable);
void foo() { auto lambda{[](auto variable){ using alias = array<get_type<variable>>; }}; lambda(int{}); }
```
本机实测：gcc-11.4.0 rc=0、gcc-16.2.0 rc=0（接受）；clang-13.0.1 rc=1、clang-17.0.6 rc=1（拒绝："non-type template argument is not a constant expression"）。
ISO 相关：[temp.arg.nontype]、[expr.const]（常量表达式要求）。reporter 自己更正过初判；本文件只抄实测与条文位置。
官方 status（现 curl）：NEW（2025-03-12）。

### case 129335 — 嵌套成员模板推导指南（ICE regression）

> **更正（2026-12-14 晚，读官方 bug 原文后）**：本条早先记为"版本分歧 / P1814R0"。错。官方 summary 明写 `[14/15/16/17 Regression] ICE in tsubst_template_args with nested class template argument deduction and inherited constructors`，是一条 **ICE regression**。下面的简化用例（C++20 显式实参）**不触发 ICE**；真正触发的是**模板上下文里的函数式 CTAD** 形态（`template<class T,int N> auto make(){ return Outer<0>::Io(Span<T,N>{}); }`）→ GCC 14.4/15.3/16.2 都 `internal compiler error: in tsubst, at cp/pt.cc:16714`（实测），GCC 11.4 只报 rc=1 不 ICE（与 `14+` regression 一致）。上游 patch（Richard Qin，2026-12-05）已在本地 GCC 15.3 应用并验证 red→green（rc=4 ICE→rc=0）。见 `gcc-129335-fix/PROOF.md`。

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
本机实测（这个简化用例）：gcc-11.4.0 rc=1（拒绝：deduction guide 诊断）、gcc-16.2.0 rc=0、clang-13.0.1 rc=0、clang-17.0.6 rc=0。
官方 status（现 curl 2026-12-14 晚）：NEW（2026-12-05）。

## 三、口径（以官方 status 为准，本轮现 curl）

本批 4 条深挖的官方 status：NEW 3（116967/119247/129335）、UNCONFIRMED 1（124600）。30 条整体：NEW 8 / UNCONFIRMED 8 / ASSIGNED 3 / RESOLVED 11。新发现 bug = 0（全部为上游已存在报告，发现权归原 reporter）。

## 四、五条硬规则自查

1. 判定权只在官方管理员：是（本文件不写任何"成立/错误"结论，只陈述实测+条文+status）
2. 不使用结论性错误判定措辞：是（本文件只写 rc 与条文原文，措辞扫描 0 命中）
3. 加 comment 必须有可跑复现代码：是（未提任何 comment；4 条均有可跑 cpp）
4. 可指对方引错条文但不下"bug 不成立"结论：是（129335 的"我方实测与上游陈述不一致"只标事实，不下结论）
5. 别人能预测的别重复做：是（30 条先按 status/日期筛，只对 4 条有明确分歧方向的拉 comment + 实测）

## 五、云端发布（C5，2026-12-14 晚实测）

目录现共 **31 个文件 / 201832 B**，全部已上传 s3://staroceans.org/study/2026-12-14/ 并设为 public-read（首次上传默认 private、线上 403，与 12-13 对象 ACL 对比后补 `s3cmd setacl --acl-public` 修正）。线上路径 https://www.staroceans.com/study/2026-12-14/ ；抽查 01 md、03 HTML、04 md、gcc-129335-fix/PROOF.md、verification-proof.png、i139387-fix/i139387-fix.patch 等均 HTTP 200。S3 对象数 31 / 总字节 201832，与本地 `find . -type f` 逐字一致。
（早先本稿写"9 个对象 / 24051 B、HTML 12049"是上传当时的快照，后经 129335/i139387 大量新增已过时，现按实测更新。）

## 六、C7/C8 自洽性自查（本轮实测，带可重算命令）

C8 要求每个 tsv 表头列数 == 数据列数。本轮发现并修复三处：① examples.tsv 表头 5 列但数据 4 列（缺 std，已补 std=c++20）；② bugzilla-status.tsv 无表头且漏 id=110033（已补表头+现 curl 补该条 RESOLVED）；③ 候选数实为 30 非 29（C8 抓出，文档数字已全部更正）。

可重算命令与当前输出：
```
$ for f in *.tsv; do echo "$f: NF=$(awk -F'\t' '{print NF}' $f|sort -u|tr '\n' ',') 表头=$(head -1 $f|awk -F'\t' '{print NF}') 行=$(wc -l <$f)"; done
bugzilla-status.tsv: NF=3 表头=3 行=31
candidates.tsv: NF=4 表头=4 行=31
examples.tsv: NF=5 表头=5 行=17
$ tail -n +2 candidates.tsv|cut -f1|sort > /tmp/c; tail -n +2 bugzilla-status.tsv|cut -f1|sort > /tmp/s; comm -3 /tmp/c /tmp/s|wc -l
0    (两表 30 个 id 完全对齐)
```
