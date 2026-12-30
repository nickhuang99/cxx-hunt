# p2308r1-template-parameter-init — P2308R1 DR11/20: Template parameter initialization

**判定：DIFF**

- **规范依据**：P2308R1（DR11/20）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/temp.param.html` [temp.param] / [temp.arg.nontype]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html`（P2308R1 行：list-initialization allowed for non-type template arguments）
- **为什么引入**：统一非类型模板实参的初始化语义：C++11 起 `A<{3}>` 在语法上是 list-initialization 却不被允许，P2308R1 让 `template-argument` 用 `constexpr T v = A;` 初始化。
- **正例** `case.cpp`：类类型 NTTP `template<P p> struct S`，`S<P{1, 2}>` 三方 cc=0、run_rc=0、stdout `2`（md5 `26ab0db90d72e28ad0ba1e22ee510510`）一致。
- **反例（ftlc 拒绝合法代码，DIFF）** `neg_braced_scalar.cpp` / `min.cpp`：`template<int N> struct A {}; A<{3}> a;`——P2308R1 允许 braced-init-list 作为非类型模板实参（clang 只警告 `-Wbraced-scalar-init`，gcc 接受）。
  gcc 16.2 cc=0；clang 23.1.7 cc=0（warning）；**ftlc 0.5.5 cc=1：`error: expected an expression but found '{'`**（仅当模板参数为标量时；类类型 `P{1,2}` 写法 ftlc 通过；`A<{1+2}>` 同样 ftlc 拒绝，运行前探已证）。
- **查重**：`braced+init+template+argument` 0 命中；`list+initialization+template+argument` 7 命中全无关；`brace+template+argument` 5 命中全无关 → 未重复。
- **结论**：核心正例支持，但 ftlc 拒绝合法的 `A<{3}>` list-initialized 非类型模板实参 → **DIFF（候选 bug，方向为 ftlc 假拒绝）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
