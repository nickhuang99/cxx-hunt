<!-- doc-class: historical -->
# 第 4 章分析：别名模板与闭包类型（cppref-type_alias，5 例实测）

## 这一章在讲什么

别名模板（`template<class T> using X = ...`）看上去只是"给类型起个带参数的名字"，但这 5 个例子里藏着 C++ 近十年最有争议的一个标准空白：**当别名模板的定义里出现 lambda 时，闭包类型的唯一性（uniqueness）到底是什么粒度**。这个问题我曾经做过非常深入的研究（跨 9 个编译器版本、gdb 进 GCC/clang 前端、查 CWG issue），本章把那个研究的结论浓缩进来，因为 ex03 正是这个问题的核心。

## 深入讲两个例子

**ex00——别名模板的基础语义。** `template<class T> using Vec = vector<T, Alloc<T>>;`，然后 `Vec<int> v;` 与 `vector<int, Alloc<int>> v;` 完全等价。ISO `[temp.alias]/2`：当 template-id 指向别名模板特化时，它**等价于**把模板实参代入 defining-type-id 得到的类型。这里没有运行期开销、没有新类型——Vec 不是类，只是类型的另一种写法。这个"等价而非新类型"的性质，正是后面所有推导行为的根源：因为 Vec<T> 会被展开，模板实参推导看不到"Vec"这个名字（alias name is never deduced）。

**ex03——`template<class T> using A = decltype([]{});` 的闭包类型悖论。** cppreference 注释写：`A<int> and A<char> refer to different closure types`（A<int> 和 A<char> 是不同的闭包类型）。这符合 `[temp.alias]/5` 逐字规定："The type of a lambda-expression appearing in an alias template declaration is **different between instantiations** of that template, even when the lambda-expression is not dependent."——不同实例（A<int> vs A<char>）闭包类型不同，清楚明白。

但标准对"**同一个实例出现两次**"（如 `A<int>` 在函数参数和定义符里各出现一次，`is_same_v<A<int>, A<int>>`）**保持沉默**。这正是 CWG Issue 2794「Uniqueness of lambdas in alias templates」（状态 open，2023-04-19 提交至今近 3 年未决）的核心。两大主流实现给出相反答案：

- **GCC**（含 `dependent_opaque_alias_p` / `dependent_alias_template_spec_p` 闸门）：同一实例两次出现视为**同一**闭包类型，`is_same_v<A<int>,A<int>>` 为真。GCC 源码注释自称字面读法会 "incorrectly" 产生不同类型。
- **clang**（TransformLambdaExpr 每次实例化重建闭包类型，无缓存）：同一实例两次出现**重建两次**，`is_same_v<A<int>,A<int>>` 为假。

我实测 clang 13→23.1.7 全判 false、GCC 11/14/15/16 全判 true。更要命的是 clang 的**自相矛盾**：`int g(LN<1>)` 与 `g(LN<1>{})` 不匹配（接受代码却静默丢弃函数定义，.o 零符号）；同一签名两个定义 clang 接受而 GCC 报 redefinition。但这三条都是"实现层自相矛盾"，不构成"违反标准条文"——因为标准沉默。按我固化的三层判据（①标准明确 ②标准空白 ③实现矛盾），本例落 ②+③，定性为"标准空白（CWG 2794 open）+ clang 实现自相矛盾"，**不是**简单的"clang 有 bug"。

**为什么 GCC 会做这个闸门。** 我从 GCC 源码找到了直接证据：`gcc/cp/pt.cc:6881` 的 `dependent_opaque_alias_p` 有三个分支，第二分支正是 `decltype(lambda)` 别名这种情形，注释写明要阻止 "substitution into each occurrence ... incorrectly yield a distinct lambda type"（对每次出现做替换会错误地产生不同 lambda 类型）。这段 lambda 代码来自 commit 5238367161（Patrick Palka，2024-07-25），原本目的是修 PR115897 的依赖属性问题，lambda 闭包类型是副作用——所以直接搜 "lambda" 的 commit 历史搜不到它。clang 侧则从 `clang/lib/Sema/SemaTemplateInstantiate.cpp:3270` 的注释找到对应机制："lambda closure types are recreated when instantiating"，`TransformLambdaExpr` 没有缓存，每次实例化都重建闭包类型。两侧机制的对比让"为什么分歧"有了源码级的解释，而不是停留在"实测就是不一样"。

## 实测发现的现象

5 例在四编译器上，ex00/ex01/ex02/ex04 行为一致，唯一分歧就是 ex03 的闭包类型同一性。这个分歧的判据不是"谁对谁错"，而是标准 `[temp.alias]/5` 只规定了 "different between instantiations"（不同实例之间），对同一实例沉默——这是我在 `findings/lambda-closure-type-alias.md` 和两次 LLVM issue 评论（#139387、#123414）里详细论证过的。本机实测与历史研究完全一致。

## Not Done / 不确定

- 5 例里只有 ex00/ex03 深入讲了规则，ex01/ex02/ex04 未逐条展开。
- CWG 2794 仍 open，委员会未定论，故 clang 与 GCC 谁更符合"最终标准"无法定论——只能说 GCC 读法更接近委员会在 issue 里表达的倾向（"the first example ought to be well-formed"），但这是倾向不是结论。
- 本轮未重跑 9 编译器矩阵，上述行为引用的是此前已落盘、已推送的实测数据。
