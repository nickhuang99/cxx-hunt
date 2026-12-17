<!-- doc-class: normative -->
# 12-18 笔记 05：今日唯一新 bug 候选 —— GCC 11.4 的 alias-template-lambda 作为模板形参默认实参的 ICE（查重后确认为既有 PR107457 的旧分支，非新 bug）

## 一、现象与最小复现（今天实测）

```
$ cat t19_alias_lambda_tmpl_param_default.cpp
template<class T> using A = decltype([]{ return 0; });
template<class T, class U = A<T>> struct S{};
S<int> s;
```
```
$ /usr/bin/g++-11 -std=c++20 -fsyntax-only t19_alias_lambda_tmpl_param_default.cpp
t19_alias_lambda_tmpl_param_default.cpp: In substitution of 'template<class T> using A = decltype (<lambda>) [with T = T]':
t19_alias_lambda_tmpl_param_default.cpp:2:31:   required from here
t19_alias_lambda_tmpl_param_default.cpp:1:38: internal compiler error: Segmentation fault
```
实测（3 次重复一致，脚本 `/home/nick/workspace/_tmp/hunt21`）：
- gcc 11.4.0 → **ICE（Segmentation fault）rc=1**
- gcc 14.4.0 → rc=0（接受）
- gcc 15.3.0 → rc=0
- gcc 16.2.0 → rc=0
- clang 13/17/22/23 → rc=0（全部接受）

## 二、查重结果（先查重再谈 bug）

Bugzilla REST 搜索 `summary=alias template lambda ICE default template argument` 命中 **PR107457**
「ICE when template lambda alias used as default template argument」（2022-10-29，**RESOLVED FIXED**，
Patrick Palka 2024-04-12 commit r14-9938-081c1e93d56d「c++: templated substitution into lambda-expr
[PR114393]」，修于 GCC 14）。

我的用例与 PR107457 的首帖用例**逐字符同构**：
```
template<class T> using lambda = decltype([]() {});
template<class R, class F = lambda<R>>
void test() {}
int main() { test<int>(); }
```
（我的是 `struct S`，首帖是 `void test()`；两者都报同一个 `In substitution of 'template<class T>
using ... = decltype (<lambda>) [with T = R]'` + `internal compiler error: Segmentation fault`。）

⇒ **不是新 bug**，是在 GCC 11 分支（未修）上复现的既有 PR107457，已在 GCC 14 修复。
按操作员口径应记为「本机复现既有已修复 PR 的旧分支」，不计今日新 bug。

## 三、同一族但**仍未修**的上游 bug：PR109781（NEW，2026-11-09 仍活跃）

```
template <auto A = []{ return []{}; }> struct C {};
```
- 上游 PR109781（Eric Niebler 2023-05-08 报，status NEW，keywords c++-lambda / rejects-valid，
  version 14.0，cf_known_to_work 10.3.0；2026-11-09 last_change 仍 NEW）。
- 今天 8 编译器实测（z5.cpp / z1.cpp）：
  - gcc 11.4 → rc=1 `error: lambda-expression in template parameter type`
  - gcc 14.4 → rc=1 同一错
  - gcc 16.2 → rc=1 `sorry, unimplemented: local class in lambda in template parameter list`
  - clang 13/17/22/23 → rc=0（全部接受）
  - **gcc 15.3.0 异常 rc=0**（接受，与上游 14/15/16 全报错不符）。

**gcc 15.3.0 异常的解释**（我单独核查，未下结论）：15.3.0 那棵树打了自研 error.cc 补丁
（`grep -c aggr_printing_guard` = 4），且 strings cc1plus 未见该符号；是否为补丁副作用未取证；
**故这条读数不引用为「上游行为」，已单列 evidence/note-gcc153-localpatch-anomaly.txt**。

## 四、今天另一个「非 bug」候选（写出来防止误报）

- `alignas(1) int x;`（[dcl.align]/5 说 alignas 不得比省略时更弱）：GCC 11/14/15/16 全 rc=0 接受，
  clang 全 rc=1 拒绝；**但** Bugzilla 有 **PR65685**「Reducing alignment with alignas should be
  rejected」（NEW）→ 已是已知未修 bug（clang 对 GCC 错的方向不是我新发现），且 GCC 默认加
  `-pedantic-errors` 仍 rc=0，不是扩展宽容。不重复上报。
- `S s{.a=1, .a=2};`（重复 designator）：GCC 4 家全报错 rc=1，clang 4 家只发
  `-Winitializer-overrides` 警告 rc=0 —— 查证为 clang **有意**的 C99 扩展（llvm-project#47037 closed:
  「Clang intentionally accepts the full C99 designated initializer syntax in C++ as a longstanding
  language extension… `-Werror=initializer-overrides`」）→ 不是 bug。
- `template<decltype([]{})> struct A{};`（r06）：gcc 11/14 rc=1 报 `lambda-expression in template
  parameter type`，gcc 15/16 与 clang 全 4 家 rc=0 接受 —— 4:4 分歧；查 [temp.param]/11 结构类型
  与 CWG 2542（closure type 是不是 structural type，CD7）→ 标准刚改过，gcc 11/14 是旧行为，不是新 bug。

## 五、与「新 bug ≥1 条」的关系（诚实结论）

今天**自己发现并从零查重的新 bug = 0 条**。原因是：
1. 唯一 ICE 命中 PR107457 已修（GCC14）且与首帖同构；
2. 其余分歧（alignas 弱对齐 / 重复 designator / closure 结构类型 NTTP）逐条查重后都落在
   「既有已知 PR」或「clang 有意扩展」或「CWG 刚改的标准空白」三类里；
3. 12-17 提交的 llvm #253589 今天有新动态：llvm 侧 DimitryAndric 已定位到 regression 引入点
   `83331cc9833 ([Clang] Constexpr Structured Bindings : The easy parts (#160337))`，仍 open；
   另一个 12-08 评论的 #123414 由 zygoloid 回复**反驳**了我「三症状不能同时成立」的论证
   （两条同名定义是两个不同类型函数，一致；[temp.alias]/5 要求每次出现都是新类型）—— 这条
   按操作员「不缠斗」口径不再回帖。**#253589 有维护者定位到 commit，算被受理，但仍不是 confirmed，
   继续 0 星口径。**

原样最小例已复制到本次目录：t19_alias_lambda_tmpl_param_default.cpp、z5.cpp、m1.cpp。

## 六、补充中文论述：为什么把「新 bug = 0」写成结论而不是硬凑一条

今天在 alias-template × lambda 这条线上跑了七个变体目录（hunt21 二十例、v10 十例、z1/z5、m1），
最扎眼的两个现象是 GCC 11.4 的段错误和 GCC 16.2 的「sorry, unimplemented」。单看 rc，很容易把它们
当成两条新 bug 递上去：一边崩一边不崩、一边报 todo 一边静默。但查重走的是 REST 接口的实际数据：
第一个现象与 PR107457 的原始用例同构，且已在 2024-04-12 由 Patrick Palka 修在 GCC 14，属于「老分支未修」；
第二个现象对应 PR109781（Eric Niebler 报的 rejects-valid，状态 NEW），上游明确记着 14/15/16/17 是
回归版本。两条都在册，没有一条是新的。于是诚实的结论只能是「新 bug 0 条，复现既有 2 条，查重排除 4 条」。
写这一节的目的是让下一位执行者不必再从头走一遍同样的查重路：如果他把这两条再报一次，代价不是浪费时间，
而是重复 bug 会稀释上游对 report 的信任。另外这一轮也验证了一条纪律：GCC 15.3.0 那棵树带自研补丁，
它接受 z5 而 14/16 拒绝，这一格读数与上游冲突时应当先怀疑本地树而不是先宣布发现新行为——我没把那一格
写进上游证据，而是单列到 anomaly 说明里，等有人复核再定性。
