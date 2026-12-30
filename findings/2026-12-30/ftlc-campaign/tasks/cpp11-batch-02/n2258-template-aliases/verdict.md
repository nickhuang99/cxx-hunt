# n2258-template-aliases — Template aliases (N2258) — 支持

**判定：支持**

- **规范/文档**：N2258；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/type_alias.html`（`type alias, alias template` 节）。
- **为什么引入**：C++03 没有能给「带模板参数的类型表达式」命名的机制（`typedef` 不能是模板），导致 allocator rebinding / traits 里套 `typename X<T>::type::template rebind<U>::other` 之类的样板。N2258 用 `template<class T> using A = ...;` 直接命名类型表达式，别名在语义上等价于被别名类型（is_same 为真），并可作模板模板参数。
- **正面用例**：`case.cpp` 覆盖：顶层 alias template（`BoxOfT`）、指针别名（`BoxPtr`）、别名套别名（`BoxBox`）、作模板模板参数传入（`Wrap<Box,int>`）、类模板内嵌套 alias（`Outer<T>::Inner` / 成员模板别名 `Rebox`）、经典 allocator-rebind 写法。
  三方 cc=0，run rc=0，输出逐字节相同（md5 d1aa3a9abec31bf631a0b7ffefecdabe）：`42 7 3 5 9 42` / `same=1,1,1`（is_same 三个断言都为 1）。
- **边界/反例**：`ext_alias_non_template.cpp`（alias 到非模板类型 `A<int>` 作普通类型使用）三方 cc=0 run=0；`ext_alias_specialize.cpp`（对 alias template 做偏特化 `using A<T*> = ...`，N2258 禁止）三方 cc=1 均拒绝。
- **FTM**：`__cpp_alias_templates` 三方均 = 200704L（`-std=c++11 -dM -E -x c++ /dev/null`）。
- **结论**：三方一致，支持。
