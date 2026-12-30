# n2437-explicit-conversion-operators — Explicit conversion operators (N2437) — 支持

**判定：支持**

- **规范/文档**：N2437；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/explicit.html`、`/language/explicit_cast.html`。
- **为什么引入**：C++03 只有 `explicit` 构造函数、没有 `explicit` 转换运算符，导致 safe-bool idiom（`operator bool` 隐式 + 内嵌 `operator void*` 或 `!(a == b)`）无法同时阻止隐式转 int 又想用 `if (x)`。N2437 让 `explicit operator bool()` 只在 contextual conversion（if/while/&&/||/!/?: 条件/条件表达）处可用，`static_cast` 显式可得，但 `int x = obj` 或算术隐式转换被拒。
- **正面用例**：`case.cpp` 覆盖：`explicit operator bool` 在 `if`/`!`/`?:`/模板条件表达式 `cond(T&)`、`static_cast<bool>`；`explicit operator int` 在 `static_cast<int>` 及 `static_cast<int>(ei) + 1`；非 explicit `operator bool` 作对照。
  三方 cc=0，run rc=0，输出逐字节相同（md5 8beed88337216b16b982831de068ecd3）：`if_eb=1` / `if_eb_false=1` / `bool_ctx=1` / `cond=1,1` / `static_cast=42` / `val=43` / `ternary=7` / `direct_bool=1`。
- **反例/边界**：
  - `ext_implicit_int.cpp`（`int x = s;` explicit operator int 不可隐式调用）三方 cc=1 拒 — 一致。
  - `ext_implicit_bool_to_int.cpp`（`int x = s;` explicit operator bool 不隐式转 int）三方 cc=1 拒 — 一致。
  - `ext_bool_arith.cpp`（`s + 1` explicit bool 不进算术）三方 cc=1 拒 — 一致。
  - `ext_bool_op_negation.cpp`（`!s` contextual bool）三方 cc=0，输出 rc=255 — 一致。
  - 首版 case.cpp 的两个不合标准写法（`(int)eb` 直接 cast 与 `== ` 比较）也曾三方一致 cc=1 拒（已剔除出 case，保留为对照）。
- **FTM**：N2437 无专属 `__cpp_` 宏。
- **结论**：三方一致，支持（正例与全部反例均一致）。
