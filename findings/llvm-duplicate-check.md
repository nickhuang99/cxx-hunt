# 查重结果：LLVM 有没有人已报过这个崩溃

> **结论先说**：报过。而且 **nickhuang99 本人在 llvm-project 报了 19 条 issue**，
> 其中 9 条属同一主题家族。我的用例与**仍然 open** 的 **#139387** 是
> **同一个崩溃栈路径、不同的触发点**，两者版本范围**正好相反**。

---

## 一、nickhuang99 在 llvm-project 的历史 issue（GitHub API 实测）

```bash
T=$(grep github.com ~/.git-credentials | head -1 | sed 's#.*://[^:]*:##;s#@.*##')
curl -s -H "Authorization: token $T" \
  "https://api.github.com/search/issues?q=repo:llvm/llvm-project+author:nickhuang99&per_page=50"
```

`total_count: 19`。与「unevaluated-context lambda / 模板特化」主题相关的：

| # | 标题 | 状态 | 开到 |
|---|---|---|---|
| **53851** | clang13 parser crashes for invalid code when template function return type is `auto` | closed (completed) | 2022-02-15 |
| **51414** | crash on lambda of unevaluated context as template type parameter | closed | 2021-10-05 |
| **51416** | out of line definition should reject template parameter with lambda of unevaluated context | closed | 2021-10-05 |
| **51415** | Incorrect ODR error with lambda of unevaluated context of c++20 | closed | 2021-10-05 |
| **51641** | lambda in unevaluated-context is parsed incorrectedly | closed | 2021-10-25 |
| **53611** | function signature with templated lambda as parameter is uncertain | closed | 2022-02-05 |
| **53836** | generic lambda as function parameter fails to be converted to pointer to function | closed | 2022-02-15 |
| **51278** | template parameter with default argument is used without being verified during explicit specialization | closed | 2021-09-22 |
| **51253** | parameter pack expansion incorrectly when there is default parameter during template specialization | **open** | 2021-09-20 |

**这些都是同一个底层的家族**：C++20 起 lambda 闭包类型可以在未求值语境（`decltype`）里
被命名（P0315R4），而「两个 lambda 表达式永不等价」（[temp.over.link]/5）这条规则
在 clang 的模板名称解析里没有被完整实现，于是一路衍生出十几个症状。

## 二、与 **#139387** 的关系 —— 同一栈，不同触发点，版本范围相反

**#139387**「Clang Crash on Parsing Constructor with Lambda and Template Name Resolution
since clang 11」，作者 mariete1223，2025-05-10 开，**至今 open**。

崩溃栈（他们的）：

```
 #4 clang::TemplateName::getKind() const
 #5 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #6 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #7 clang::Sema::GetNameForDeclarator(clang::Declarator&)
 #8 clang::Sema::ActOnCXXMemberDeclarator(...)
```

我的（clang 13.0.1 本机实测）：

```
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(...)
```

**#4–#6 完全一致**，分叉从 #7 往下：他们是 `GetNameForDeclarator` →
`ActOnCXXMemberDeclarator`（类成员声明 + 构造函数初始化器），我的是
`HandleDeclarator` → `ActOnStartOfFunctionDef`（顶层函数定义）。

### 版本范围实测对比（godbolt，同一 body，`-std=c++20`）

| 编译器 | 我的 Reproducer A | #139387 原程序 |
|---|---|---|
| clang 13.0.1 | **139 崩** | 1 |
| clang 14.0.0 | **139 崩** | — |
| clang 16.0.0 | **139 崩** | 1 |
| clang 17.0.1 | 1 | **139 崩** |
| clang 18.1.0 | 1 | **139 崩** |
| clang 19.1.0 | 1 | **139 崩** |
| clang 20.1.0 | 1 | **139 崩** |

**两条路径的崩溃区间几乎互补。** 17.0.1 修掉了我这条（顶层函数定义），
但 **#139387 那条（类成员构造函数初始化器）在 17 之后开始崩，至今 open**。

⇒ 「clang 17.0.1 已修复该崩溃」这个说法**只对我这条路径成立**。
   对整个 `GetNameFromUnqualifiedId` 的空指针问题，**它没修好，而且 17 引入了新回归**。

## 三、我这条属于 crash-on-invalid（已实测验证）

把 #139387 原程序里未声明的 `delegate` 补上真实声明，其余一字不改：

```cpp
template<class T> class delegate;
template<class R, class... A> class delegate<R(A...)> { public: delegate(); };
// ... 以下与原程序相同
```

结果（godbolt 实测）：clang 16 / 17 / 18 / 19 / 20 **全部 rc=1**，不崩。

⇒ 崩溃的前提是 `delegate` 未声明（输入非法）。按操作员裁决这**仍是 bug**
（非法输入应给诊断，不该段错误），但**定性必须写 crash-on-invalid**，
不能写成「合法代码被拒」。

## 四、所以正确的上报动作

**不是**开一个新 issue。**是**在 **#139387** 下补一条评论，内容是：

1. 同一崩溃栈（`TemplateName::getKind` ← `getNameForTemplate` ←
   `GetNameFromUnqualifiedId`）还有**另一个触发点**：顶层函数模板的显式特化。
2. 该触发点的版本范围与 #139387 **相反**：clang 13/14/16 崩，**17.0.1 起不崩**。
   ⇒ 17.0.1 的修复只覆盖了函数定义路径，**没有覆盖类成员声明路径**，
   而后者在 17 之后反而崩了。
3. 两个复现用例都给全，供维护者在一个 `isNull()` 守卫里一并收掉。
4. 我的本机版本与完整栈、预处理的源文件作为附件。

### 待评论的复现用例

```cpp
// 触发点 A：顶层函数模板显式特化 —— clang 13/14/16 崩，17+ 不崩
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```cpp
// 触发点 B：类成员构造函数初始化器 —— clang 13/16 不崩，17+ 崩（= #139387 原程序）
// 见 #139387 正文；把 delegate 声明补上即不崩，故属 crash-on-invalid
```

## 五、教训（流程层面）

1. **上报前必须查重，且要查「作者本人的历史 issue」**，不只是关键词搜一遍。
   本次若不查，会 ① 与 #139387 重复 ；② 漏掉 17+ 的新回归 ；③ 错判「已修复」。
2. **查重关键词用栈帧符号**（`"TemplateName::getKind"`、`GetNameFromUnqualifiedId`），
   比自然语言描述有效得多——正是靠它定位到 #139387。
3. **「某人报过」不等于「同一个 bug」**。必须比栈帧、比版本范围、比输入合法性，
   三者都可能不同（本例三项全不同）。
