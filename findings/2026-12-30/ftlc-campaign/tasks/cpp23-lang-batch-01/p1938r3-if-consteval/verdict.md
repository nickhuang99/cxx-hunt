# p1938r3-if-consteval — 支持

**判定：支持**

- **规范**：P1938R3（if consteval）；cppreference `language/if.html`（consteval if 子句 + `__cpp_if_consteval`）。
- **为什么引入**：`std::is_constant_evaluated()` 只能用 `if` 表达式，无法在常量求值分支调用 immediate function（consteval）；`if consteval` 让真分支只在常量求值时求值、假分支只在运行期求值，是语言构造。
- **用例**：`case.cpp` 覆盖 `if consteval { immediate(n)+1 } else { n+2 }`、否定形式 `if !consteval`、语句位置 `if consteval { r = ... }`，并用 constexpr 变量与运行期变量区分两条路径。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，输出相同（md5 e087d137134996faa039a7f52a8cc00c，`a=31 b=5 c=203 d=103 e=40 k=4`）。
- **FTM**：`__cpp_if_consteval=202106L`，ftlc=gcc=clang。
- **判定：支持**。
