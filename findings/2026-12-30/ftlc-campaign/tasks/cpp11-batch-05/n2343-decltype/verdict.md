# N2343/N3276 — decltype (FTM)

**判定：支持**

- **规范**：N2343（Decltype）、N3276（decltype(auto) 相关 DR 落地，C++11 应用）；C++11 [dcl.type.simple] / [dcl.type.decltype]；cppreference `language/decltype.html`。
- **为什么引入**：C++11 需要从表达式推导类型并保留引用/ cv 限定语（C++03 的 `sizeof`/`typeof` 不够）；`decltype(e)`：非括号 id 表达式/类成员访问取声明类型，其他左值 → `T&`，xvalue → `T&&`，prvalue → 非引用类型；并可用于尾返型与 SFINAE。
- **用例**：`case.cpp` —— 15 条 `static_assert`（`decltype(gi)=int`、`decltype((gi))=int&`、`decltype(ci)=const int`、`decltype(lref())=int&`、`decltype(prvalue())=int`、`decltype(xref())=int&&`、数组 `int[4]`、`decltype(std::move(gi))=int&&`、模板 `-> decltype(a+b)` 推导 int/double）。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run=0，md5 2988f1a72d9a，三方 `7 7`。
- **FTM**：`__cpp_decltype` 三方均 200707L（ftlc=gcc=clang，无差）。其它 FTM 差属 known #701，不重复报。
- **判定：支持**。
