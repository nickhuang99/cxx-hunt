# p0847r7-deducing-this — 支持

**判定：支持**

- **规范**：P0847R7（Deducing this）；cppreference `language/member_functions.html` / `language/lambda.html`（explicit object parameter）+ `feature_test.html`（`__cpp_explicit_this_parameter`）。
- **为什么引入**：成员函数无法泛化地命名自己的对象类型，导致 CRTP 与 const/非 const/右值四份重载样板；显式对象参数 `this Self` 让对象类型被推导，支持递归 lambda 与单函数体覆盖 &/const&/&&。
- **用例**：`case.cpp` 覆盖 `kind(this const Counter&)` / `kind(this Counter&)` 双推导、`take(this Counter&&)`、递归 lambda `auto fib = [](this auto self, int n)`（fib(10)=55）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_rc=0，三方输出相同（md5 49a49a90d3354d404b13e5ed71d4d3b1，`fib=55 k1=lref k2=const_lref moved=7`）。
- **边界**：`ext_derived_this.cpp`（派生类 + 模板显式对象参数）：gcc_cc=0 clang_cc=0 ftlc_cc=0，md5 0c1ae0514b59a7aa311a400cb1ce8ffd（`2 2 3`）。
- **FTM**：`__cpp_explicit_this_parameter=202110L`，ftlc=gcc=clang。
- **判定：支持**。
