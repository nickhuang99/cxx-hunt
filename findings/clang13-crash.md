# clang 13–16 前端崩溃（clang 17.0.1 已修复）

实测环境
- clang: `clang version 13.0.1 (https://github.com/llvm/llvm-project 75e33f71c2dae584b13a7d1186ae0a038ba98838)`
  安装位置 `/usr/local/bin/clang++`，库 `/usr/local/lib/libclang-cpp.so.13`
- gcc 对照: GCC 16.2.0（`/mnt/sda1/gccdev/install/bin/g++`），另用系统 g++ 11.4 复核
- 系统头文件需显式给：`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`
  （clang 13 在本机找不到 GCC 11 的 libstdc++ 头，不补会误报 "file not found"，那是环境不是缺陷）

## 最小复现用例（单行，3/3 稳定崩溃）

```cpp
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

```bash
/usr/local/bin/clang++ -std=c++20 \
  -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
  -fsyntax-only min.cxx
# exit = 139 (SIGSEGV)
```

等价两行版本（带主模板，更贴近真实代码）：

```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```

## 崩溃栈（取自上例，逐帧实测）

```
 #5 clang::TemplateName::getKind() const
 #6 clang::ASTContext::getNameForTemplate(clang::TemplateName, clang::SourceLocation) const
 #7 clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
 #8 clang::Sema::HandleDeclarator(clang::Scope*, clang::Declarator&, llvm::MutableArrayRef<clang::TemplateParameterList*>)
 #9 clang::Sema::ActOnStartOfFunctionDef(...)
#10 clang::Parser::ParseFunctionDefinition(...)
#11 clang::Parser::ParseSingleDeclarationAfterTemplate(...)
#12 clang::Parser::ParseTemplateDeclarationOrSpecialization(...)
```

`current parser token '{'`，判空缺失点在 `GetNameFromUnqualifiedId` 的
`IK_TemplateId` 分支：`Name.TemplateId->Template.get()` 取到一个 null/失效的
`TemplateName`，直接喂给 `ASTContext::getNameForTemplate` → `TemplateName::getKind()`。
上游 2026-02 的 PR #181404（`[Sema] Fix crash on invalid operator template-id`）
在同一函数同一分支加了 `isNull()` 守卫，属于同类缺陷的另一种触发路径。

## 触发条件（逐轴二分，全部实测）

| 变体 | 是否崩溃 |
|---|---|
| 有主模板 + 函数体 | 崩 |
| 单行，无主模板 | 崩 |
| 只有声明（分号，无函数体） | 崩 |
| 语言标准 `-std=c++17` | 不崩（rc=1，正常报错） |
| 语言标准 `-std=c++20` / `-std=c++2a` | 崩 5/5 |
| 语言标准 `-std=c++2b` | 崩 5/5 |
| lambda 体为空 `[]{}` | 不崩 |
| lambda 体 `return;`（void） | 不崩 |
| lambda 体 `1+1;`（无 return） | 不崩 |
| lambda 体 `return 0;`（非 void 推导） | **崩** |
| 显式尾置返回 `[]()->int{return 0;}` | 崩 |
| 显式尾置返回 `[]()->void{}` | 不崩 |
| 参数类型不用 lambda（`int t`） | 不崩 |
| lambda 有形参无返回 `[](int){}` | 不崩 |

收敛结论：**触发需同时满足** —— (a) C++20 及以后（lambda 出现在未求值语境，
P0315R4）；(b) lambda 的推导/声明返回类型是**非 void**；(c) 该 lambda 闭包类型
同时出现在模板实参列表和声明符里。

## 版本边界（godbolt 独立实测，2026-12-07 补）

本机只有 clang 13，无法判定缺陷是否仍在。用 godbolt API 在**不改任何本地环境**的前提下
拿到完整矩阵（合法两行版，`-std=c++20`，取返回 JSON 的 `code` 字段）：

| 编译器 | 退出码 | 结论 |
|---|---|---|
| clang 13.0.1 | **139** | SIGSEGV |
| clang 14.0.0 | **139** | SIGSEGV |
| clang 16.0.0 | **139** | SIGSEGV |
| **clang 17.0.1** | **1** | **已修复** —— clean error，无崩溃 |
| clang 18.1.0 | 1 | clean error |
| clang 19.1.0 | 1 | clean error |
| GCC 13.1 / 14.1 / 16.1 | 1 | 自始干净拒绝 `'f' is not a function template` |

**⇒ 崩溃区间 = clang 13 … 16；修复发生在 17.0.1。**

复现命令（无需 key）：

```bash
curl -s -X POST "https://godbolt.org/api/compiler/clang1600/compile" \
  -H "Content-Type: application/json" -H "Accept: application/json" \
  -d '{"source":"template<class T> void f(T t){}\ntemplate<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}",
       "options":{"userArguments":"-std=c++20","filters":{"execute":false}},"lang":"c++"}' \
  | grep -oE '"code": ?[0-9]*'     # 期望 "code":139
```

**这对 issue 定位的影响**：崩溃区间 clang 13–16，17.0.1 起消失。

**按操作员裁决（2026-12-07）：任何崩溃都是 bug，与输入是否合法、与当前版本是否
已修复无关。** 因此：

- 「单行版无主模板」**不是降级理由**——非法输入导致 SIGSEGV 同样是缺陷
  （crash-on-invalid），而且更直接、更容易写成回归测试。两个用例都上报。
- 「17.0.1 已修复」**不是撤回报的理由**——只是影响范围，说明该形状穿越三个大版本
  没有测试挡住，17 的修复是否针对性也未验证。上报即请补回归测试并确认修复意图。

## 排除项

- 不是后端/优化器问题：`-emit-llvm -Xclang -disable-llvm-passes -c` 仍然 rc=139。
  纯前端。
- 不是 C++20 的 lambda-in-unevaluated-context 特性本身：同样的写法在 C++17 下
  只是干净地报错。是 C++20 新增可达路径上的空指针。
- 不是本机 clang 安装损坏：其余 863 个用例里没有一个 clang 崩溃。

## GCC 对照

```bash
/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -fsyntax-only min.cxx
# rc=1，干净报错，无 ICE
```

## 这批 866 用例里 clang 的完整画像

| 类别 | 数量 |
|---|---|
| clang 自身崩溃（本条，3 个用例同一根因） | 3 / 866 |
| clang 拒 / 两代 gcc 都收 | 7 / 866 |
| gcc 拒 / clang 收 | 86 / 866 |

3 个崩溃用例：
`gen/g_cast_target_L_ret.C`、`gen/g_param_byref_L_ret.C`、`gen/g_param_byval_L_ret.C`
——都是 `decltype([]()->int{return 0;})` 出现在模板实参与声明符两侧的同一形状，
归约后即本文的最小用例。

## 附：不在本报告范围内的分歧（需另外判据）

`mutate/cases2/*outofline*` 那 16 个「gcc 拒 / clang 收」的用例，
gcc 报 `ambiguating new declaration`：gcc 把 `decltype(+[]{})` 算成
`void(*)()`（无捕获 lambda 的指针退化），于是特化里的 `const decltype(+[]{})`
与主模板的 `const X` 归约成同一类型，判为重复声明。
clang 反而接受并成功编译出目标文件（1240 字节 .o）。
这是**语义分歧**而非崩溃，谁对需要查 [expr.unary.op]/[temp.deduct] 的条文，
不宜直接当成 clang 的缺陷上报。
