# cwg2518-static-assert-template — 判定: 支持

**特性**：CWG2518 / P2593R1「Clarify reporting of diagnostic directives and allow static_assert of non-value-dependent expressions in a template context」（DR98/11，C++23）。**为什么引入**：C++11 起，模板定义里的 `static_assert(false, "...")`（非值依赖的假表达式）在定义处即被诊断为非法，写「依赖失败」必须绕道 `dependent_false<T>` 变量；CWG2518 把它改为仅在实例化时才失败，并明确 `static_assert` 在 if-constexpr 丢弃分支也不诊断（cppreference `language/static_assert.html` DR 表：`CWG 2518 (P2593R1) C++11 uninstantiated static_assert(false,"") was ill-formed → made well-formed`，示例注释 `// OK because of CWG2518/P2593R1`）。`__cpp_static_assert`：gcc 201411L / clang 202306L / ftlc 201411L（P2593 的 202306L 是 C++26 用户消息值，非本 DR 必需；cd: 三者都 ≥ C++17 的 201411L）。
**正例 case.cpp**（`template<class T> struct bad_type { static_assert(false, "..."); };` 未实例化、`template<class T> void f(){ static_assert(false); }` 未实例化、以及 `if constexpr(sizeof(T)>100) static_assert(false)` 丢弃分支）：三方 cc=0，输出相同 `ok`（md5 eff5bc1ef8ec9d03e640fc4370f5eacd）。
**负例 neg_instantiate.cpp**（`bad_type<int> x;`）：三方 cc=1（clang/ftlc：`static assertion failed: error on instantiation`；gcc 同样报错并带 instantiation note）。
**判定：支持**。
