# N3053 — Defaulted move special member functions

**判定：支持**

- **规范**：N3053（Defaulted move constructors / move assignment）；C++11 [class.copy] / [class.copy.assign]；cppreference `language/move_constructor.html`、`language/move_assignment.html`。
- **为什么引入**：C++11 允许 `T(T&&) = default;` / `T& operator=(T&&) = default;` 让编译器生成逐成员 move；且规则：用户声明复制构造/复制赋值/析构会抑制隐式 move 构造，而显式 `= default` 的 move 在无用户声明复制操作时不被删除。
- **用例**：`case.cpp` —— 带 `HasMove(HasMove&&) = default; operator=(HasMove&&) = default;`（显式删除 copy 以验证 move 路径被选中）；`OnlyMove` 仅含 defaulted move 的 trait 检查；`static_assert(is_move_constructible / !is_copy_constructible / is_move_assignable)`；运行 `HasMove m(std::move(h))`、`t = std::move(m)` 检查成员 `std::string` 内容、moved-from 仍有效。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run=0，stdout 逐字节相同（md5 1bf5cbcd353d：`traits ok` / `m=42 s=hello-world-string` / `after-move-valid=1` / `t=42 s=hello-world-string`）。
- **边界**：`std::is_move_constructible<HasMove&>` 三方均因引用折叠/引用不能绑定而返回 true 的问题被移除（C++11 [meta.unary.prop] 对参照类型 `is_move_constructible` 为 true，不属本 feature）；`!is_copy_constructible` 三方一致。
- **判定：支持**。
