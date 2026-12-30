# n2439-ref-qualifiers — ref-qualifiers (N2439) — 支持

**判定：支持**

- **规范/文档**：N2439；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/member_functions.html`（`ref-qualifiers` 节）、`/language/overload_resolution.html`。
- **为什么引入**：C++03 的成员函数没有 `this` 的值类别限定，`obj.f()` 和 `S().f()` 走同一重载，无法为右值对象（临时/被 move 的对象）提供不同行为（比如 move 出成员、`operator[]` 区分临时）。N2439 允许 `f() &` / `f() &&` / `f() const &` 等限定，重载决议按隐式对象参数的值类别选择；被 & 限定的不能对右值调用、&& 限定的不能对左值调用。
- **正面用例**：`case.cpp`：`S::value()` 的 `&` / `&&` / `const &` 三个重载分别命中（左值 3、临时 50、const 左值 104）、各重载计数、`std::move(l).value()` 走 && 重载、`T::bits_of` 在临时对象上取负、成员变量访问。
  三方 cc=0，run rc=0，输出逐字节相同（md5 28625731083593a4907a45f53637c863）：`l&=3 r&=50 cl&=104` / `counts=1,1,1` / `after_move_l=1 r=2` / `T=-7,-7` / `member_lvalue=3`。
- **反例/边界**：
  - `ext_call_rvalue_on_lvalue.cpp`（`S s; s.f()` 调 `f() &&`）三方 cc=1 拒 — 一致。
  - `ext_call_lvalue_on_rvalue.cpp`（`S().f()` 调 `f() &`）三方 cc=1 拒 — 一致。
  - `ext_ref_on_static.cpp`（`static int f() &` 对静态成员加 ref-qualifier）三方 cc=1 拒 — 一致。
  - `ext_mix_qualified.cpp`（`int f()` 与 `int f() &` 同名重载歧义）三方 cc=1 拒 — 一致。
  - `ext_const_rvalue.cpp`（`int f() const &&` 在临时上调用）三方 cc=0 run=3 — 一致。
- **FTM**：`__cpp_ref_qualifiers` 三方均 = 200710L（`-std=c++11 -dM -E`）。
- **结论**：三方一致，支持。
