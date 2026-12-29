# p1102r2-lambda-optional-parentheses — 支持

**判定：支持**

- **规范**：P1102R2（Make () more optional for lambdas）；cppreference `language/lambda.html`（since C++23 语法 (2)(3)(4)）。
- **为什么引入**：C++11 起只要捕获表后跟了 specifier（`mutable`、`constexpr`、`noexcept`、属性、尾返型）就必须写参数表 `()`，即使无参数；C++23 允许省略 `()`：`[] mutable {...}`、`[] noexcept {...}` 合法。
- **用例**：`case.cpp` 覆盖 `[] noexcept {}`、`[] () noexcept -> int`、`[n] mutable {}`、`[] constexpr {}`、`[] -> int {}`、`[]<class T> {}`、`[] {}`；并验证 mutable 捕获副本原值不变。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，输出相同（md5 f388f9ef2be137c60c3c76bd87329b5e，`f0=0 f1=1 f2=2 f3=6 f5=5 f6=4 f4=4` / `n=5`）。
- **边界**：`ext_lambda_spec_no_parens.cpp`（`[] mutable`、`[] noexcept`）三方均接受；clang `-std=c++20` 会报 extension 警告而 `-std=c++23` 干净，说明这是 C++23 专属语法。无 FTM。
- **判定：支持**。
