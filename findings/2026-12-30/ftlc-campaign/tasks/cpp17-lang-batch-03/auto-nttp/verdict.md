# Non-type template parameters with auto type (FTM) — P0127R2 — 判定：支持

- feature: `Non-type template parameters with auto type (FTM)*`  paper: P0127R2
- 依据文档: cppreference `language/template_parameters.html`（本地 `.../en/cpp/language/template_parameters.html`：C++17 起 `template<auto N>` 允许 deduce 类型）；ISO `[temp.param]` / `[temp.arg.nontype]`（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/temp.param.html`、`temp.arg.nontype.html`）
- 为什么引入: 模板实参类型由实参自动推导，不再写冗长的 `template<int N>` / `template<typename T, T N>`。

## 正向用例（case.cpp）
`template<auto N> struct Constant`、`template<auto... Ns> int count_pack()`，用 `42`、`'A'`、`true`、对象指针 `&g`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `e048242c8d081c3fdd7b0771d814dbc0`（`42 A 1 1 3`）→ **支持**。
ftlc 宏 `__cpp_nontype_template_parameter_auto 201606L` 三方一致。
边界: `template<auto& N>` 引用形参、`template<auto F>` 函数指针、枚举、nullptr、负数、`template<auto A, auto B>`、`S<1+1>` —— 三方一致（rc=0/run=0）。

## 「DIFF」候选：浮点 NTTP（min/min.cpp）——经查为 documented，不定 DIFF
`template<auto N> struct C { static constexpr auto v = N; }; int main(){ return (int)C<1.5>::v; }`
- gcc 16.2.0 -std=c++17: rc=1；clang 23.1.7 -std=c++17: rc=1（`a non-type template parameter cannot have type 'double' before C++20`）
- ftlc 0.5.5 -std=c++17: rc=0
- 但 gcc/clang 在 `-std=c++20` / `-std=c++23` 下都接受（[temp.param]/12 structural type 包含 scalar type，P1907R1）；ftlc 文档 `/tmp/rysana-os-ftlc-04df8fc/docs/differences.md:33-35` 明确写 "Every `-std=c++` value below `c++26` compiles C++23"。
→ 所以 ftlc 在 -std=c++17 下收 C<1.5> 是其 documented 的标准模式处理，不是 bug；**不报 DIFF、不写 issue-draft**。证据留在 `min/min.cpp`（min 结果仅作记录，不参与 batch 判定）。
同样 `template<auto N> constexpr auto val(){ return N; } ... val<2.5>()`、类类型 NTTP `C<S{4}>` 也是 C++20/23 合法、C++17 非法，ftlc 收，属同一 documented 行为。
