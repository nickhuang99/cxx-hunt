<!-- doc-class: normative -->
# 12-18 笔记 04：借鉴操作员日记（2021.htm / 2022.htm）的 6 个例子 + 8 编译器实跑

## 一、来源与做法

操作员第 3 条经验：日记里记录了大量的学习例子，把那些例子稍微变化一下、或者按那个思路改一改，也会发现 bug。
本次从 `/mnt/sda3/diabloforum/public_html/2021.htm`（1,977,552 B）里找到含 C++ 关键字的 `<pre>` 代码段 483 个
（其中含 template/auto/constexpr/concept/requires 的 18 个），挑出 6 个有代表性的思路，改写成带 main 的独立
最小例（`/home/nick/workspace/_tmp/diary5/`），并在 8 个编译器（GCC 11.4/14.4/15.3/16.2 +
clang 13.0.1/17.0.6/22.1.8/23.1.7）上 `-std=c++20 -fsyntax-only` 实跑。

## 二、6 个例子与实跑（evidence/diary6-matrix.tsv，6 × 8 = 48 格）

| case | 日记原话/原例（2021.htm） | 改写（变形点） | GCC4 | clang13 | clang17/22/23 |
|---|---|---|---|---|---|
| k1_operator_new_array.cpp | `void*p3= operator new[](sizeof(int)*8);` `operator delete[](p3);` | 补齐 include 与 `::` 前缀、成对释放 | 全 0 | 0 | 0 |
| k2_void_f_auto.cpp | `void f1(auto); // same as template<class T> void f(T)` | 加分定义体与调用 | 全 0 | 0 | 0 |
| k3_word_spaceship.cpp | `struct Word{ ... auto operator<=>(const Word&)const =default; }` | 用 `std::array` + 默认 <=> + 运行时 == 自检 | 全 0 | 0 | 0 |
| k4_generic_lambda_map.cpp | 泛型 lambda 作 map 比较规则（`auto genericLambda=[](auto a, auto b){return a>b;};`） | 用 `std::map<std::string,int,decltype(cmp)>` 显式传 comp 实例 | 全 0 | 0 | 0 |
| k5_template_lambda.cpp | 模板 lambda（C++20） | `[]<typename T>(T a,T b){return a+b;}` | 全 0 | 0 | 0 |
| k6_overloaded_visit.cpp | `template struct overloaded : Ts... { using Ts::operator()...; };` + 日记原话「注解上说这个 c++20 就不需要额外的 explicit deduction guide，可是我的 gcc-10.2.0 的编译器依然不认」 | 用 `std::visit(overloaded{...}, v)` 触发聚合 CTAD | 全 0 | **1** | 0 |

**唯一分歧 k6**：clang 13.0.1 报
`error: no viable constructor or deduction guide for deduction of template arguments of 'overloaded'`
（rc=1），GCC 4 家与 clang 17/22/23 均 rc=0。日记里的「gcc-10.2.0 依然不认」对应的是当年 GCC 还没实现
这条 C++20 规则（聚合类模板参数推导 with base classes），而现在 GCC 11+ 已经实现；clang 13 尚未实现，
clang 17 起才实现——**是版本门槛，不是 bug**（与 cxx_status 的 C++20 全面实现时间线一致）。

## 三、中文论述（读和改日记例子的价值）

**日记的价值在于它记的是「当年踩过的坑」，而坑会随编译器版本迁移。** 日记里 k6 那条写着
「gcc-10.2.0 依然不认」，是操作员 2021 年读书时的真实观察：`overloaded` 这个继承式聚合类型
（`template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };`）在 C++20 允许
聚合 CTAD 之后本应可以直接 `overloaded{ lambda1, lambda2 }` 推导模板参数，但当时 GCC 10.2 还没实现。
今天拿 8 个编译器去跑，结论翻转了过来：**GCC 11.4 到 16.2 全都通过，反倒是 clang 13 通不过、clang 17
以上才通过**。这条变化如果不能回到日记的语境里看，很容易被误当成「clang 有 bug」去提——而它只是
标准新特性实现时间表的正常差别。所以「借鉴日记」这条经验的正确用法，是**把日记里的老观察拿到今天的
编译器矩阵上重跑，看它是已经修了、还是换了另一家没修，然后再判断该不该提 bug**。

**变形带来的另一个层次。** 操作员日记原句写的是「lambda 没有 capture 其实就是 constexpr」，这和
k4、k5 的改写连在一起看，就指向了 12-18 笔记 03 的 d15/d03 那组例子：无捕获的闭包类型是 constexpr
可用的，而 `using L = decltype([]{})` 能不能当模板实参、在不同实例化或同一实例化里算不算同一个类型，
标准 [temp.alias]/5 只写了一半。把日记的句子往这个方向一推，就撞上了 CWG 2794 那个空白的边界；
这条线已经写成 def20 的 d02/d03/d05/d13/d15，且判明它是标准空白而非编译器缺陷——**判明「不是 bug」
本身也是有价值的结论，它能防止下一轮把它当 bug 重复上报**。

**复算方法。** 8 个编译器各自的绝对路径与附加参数（clang 要 `-isystem /usr/include/c++/11
-isystem /usr/include/x86_64-linux-gnu/c++/11`，gcc14/15/16 运行要 `LD_LIBRARY_PATH` 指到各自 lib64）
都写在 tools/compilers.tsv；矩阵每格是 `-std=c++20 -fsyntax-only <file>` 的退出码，当天现跑；空 TU
`int main(){}` 校准 8 家全 rc=0。k6 的 clang13 差异不是环境问题（加上同一组 include 参数后仍是
同一个诊断，是 std::visit 处聚合 CTAD 找不到推导指引）。

## 四、补充中文论述：日记例子的「老化」本身就是信息

这些例子里有五条在今天的 8 家编译器上全部 rc=0，说明它们当年记下的写法今天已经普遍实现；唯一还有分歧的是
k6（继承式聚合类型 `overloaded` 的聚合 CTAD）。日记里写的是「gcc-10.2.0 依然不认」，那是 2021 年读标准
时的真实观察；今天 GCC 11 到 16 全过、clang 13 仍拒、clang 17 起才过，这条「谁没实现」的名单已经换人。把新旧
名单对上，就能分清哪些是标准新特性的实现时间差、哪些才是实现错误——这一区分做不出来，就会把「clang 13 落后于
标准」误当成「clang 13 有缺陷」去提 bug，那是对升级时间线的误解，不是缺陷报告。另一个收获是 k2 那条
`void f1(auto)`：日记里当年伴随一条警告「`auto` in parameter declaration only available with
`-fconcepts-ts`」，今天 8 家都直接接受，说明该语法从 Concepts TS 走进了 C++20 正文；同样的句子放在
2021 年是「用法提醒」，放在今天重跑就是「标准已经站住」。这就是「按日记思路改一改」的实际做法：先拿原句
跑一遍 8 家矩阵确认它今天是什么身份，再决定往哪个方向变形。
