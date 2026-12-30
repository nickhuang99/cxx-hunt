# N2928/N3206/N3272 — override and final

**判定：支持**

- **规范**：N2928（Explicit Virtual Overrides）、N3206（override 的上下文关键字规则）、N3272（final）；C++11 [class.virtual] / [class.derived]；cppreference `language/override.html`、`language/final.html`。
- **为什么引入**：虚函数重写打错签名是静默新虚函数的经典 bug 源；`override` 强制编译器检查「确实重写了某个基类虚函数」，`final` 禁止继续重写或继承。
- **用例**：`case.cpp` —— `B`/`D`（`int f() const override`）/`E final : D`（`override final`）/`F`，虚派发打印 `b=1 d=2 e=3 f=4`；两个负例 `neg_bad_override.cpp`（签名不匹配标 override）与 `neg_derive_final.cpp`（继承 final 类）。
- **实测**（-std=c++11 -O0）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0，run=0，md5 b93812dc82af 三方相同 `b=1 d=2 e=3 f=4`。
  负例：`neg_bad_override.cpp` gcc/clang/ftlc 均 cc=1（`marked 'override', but does not override`）；`neg_derive_final.cpp` 三方均 cc=1（`cannot derive from 'final' base`）。
- **注**：`std::is_final` 是 C++14（N2922 系列），不在 C++11 用例里；本 case 只用 C++11 语言特性。
- **判定：支持**。
