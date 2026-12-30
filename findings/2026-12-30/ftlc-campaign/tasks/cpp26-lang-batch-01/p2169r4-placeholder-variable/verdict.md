# p2169r4-placeholder-variable — P2169R4 Placeholder variables with no name (FTM)*

**判定：DIFF**

- **规范依据**：P2169R4（C++26）；ISO 草案 [basic.scope.scope] / [dcl.spec]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`（__cpp_placeholder_variables 202306L）
- **为什么引入**：允许多个 `_` 变量/成员/结构化绑定在 C++26 里同作用域重复声明并隐式 [[maybe_unused]]，避免拆名。
- **正例** `case.cpp`：块作用域 `auto _ = 42; auto _ = 0;`、`auto [_, _] = std::pair{1,2};`、`struct M { int _; int _; };` 三方 cc=0、run_rc=0、stdout `1 8`（md5 `a25d337c4bc355160a35b25fb2c63fde`）一致；`neg_ambiguous_use.cpp`（使用被重复声明的 `_`）三方都报错 cc=1。
- **反例（DIFF）** `neg_dup_param.cpp` / `min.cpp`：`void f(int _, double _) {}`——P2169R4 覆盖变量（自动存储期变量、非静态成员、结构化绑定、lambda capture），**不覆盖函数形参**；形参 `_` 仍是同一标识符重复。
  gcc 16.2：`error: conflicting declaration 'double _'`（cc=1）；clang 23.1.7：`error: redefinition of parameter '_'`（cc=1）；**ftlc 0.5.5 cc=0**（接受并生成二进制）。
- **根因方向**：ftlc 把 `_` 的「可重复声明」豁免应用到了函数形参。
- **查重**：`placeholder+parameter` 5 命中（#1180/#1104/#726/#303/#701，全无关）；`placeholder+variable` 2 命中（#303/#701 无关）；早前 `constexpr+goto` 那类无关 → 未重复。
- **结论**：正例=支持，ftlc 把重复 `_` 形参也收 → **DIFF（候选 bug）**；FTM `__cpp_placeholder_variables` 未定义（#701）。
- **FTM**：__cpp_placeholder_variables: ftlc 未定义（gcc/clang 有）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
