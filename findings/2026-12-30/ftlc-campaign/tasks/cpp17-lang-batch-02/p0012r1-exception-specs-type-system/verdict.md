# p0012r1-exception-specs-type-system — 支持

**判定：支持**

- **规范**：P0012R1（Make exception specifications part of the type system）；cppreference `language/noexcept_spec.html` / `language/noexcept.html`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/noexcept_spec.html`）。
- **为什么引入**：C++17 前 `void()` 与 `void() noexcept` 是同一类型，导致函数指针/成员指针/模板实参无法区分可能抛异常的函数；P0012R1 把 noexcept 纳入函数类型。
- **用例**：`case.cpp` 用 `static_assert` 检查 `decltype(&nothrow)` 是 `void(*)() noexcept`、与 `void(*)()` 不同类型、`noexcept(false)` 与无注解同型、`NoThrowPF→ThrowPF` 可转换而反向不可；并用偏特化 `FnSig<R(A...) noexcept>` 区分两型。附加探针：`edge/e4_noexc_member.cpp` 检查成员指针 `void (C::*)() noexcept` 与 const 组合，均通过；`edge/i1_noexcept_override.cpp` 正常 override 输出 D；`edge/i2_noexcept_bad_override.cpp` 放宽 override 异常规范三方均拒绝。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 880d11a2f588ef62c8abb59f68380c45，`p==&nothrow:1 q==&nothrow:1` / `sig_nothrow=1 sig_throwing=0`）。
- **FTM**：`__cpp_noexcept_function_type` ftlc=201510L 与 gcc/clang 相同。
- **判定：支持**。
