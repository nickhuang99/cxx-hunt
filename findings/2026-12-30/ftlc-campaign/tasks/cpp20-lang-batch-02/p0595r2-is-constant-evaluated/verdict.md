# p0595r2-is-constant-evaluated — 判定: 支持

**feature**: std::is_constant_evaluated() (FTM)*
**paper**: P0595R2

**特性**：P0595R2「std::is_constant_evaluated()」（C++20；FTM `__cpp_lib_is_constant_evaluated` 201811L）。**为什么引入**：让 constexpr 函数能探测是否处于常量求值，在运行期走非 constexpr 设施（cppreference `types/is_constant_evaluated.html`）。

**case.cpp**：`constexpr int a = f(5)`（常量求值 → 10）、运行期 `f(5)`（→ 105）、`if consteval` 分支、运行时 `is_constant_evaluated()` 为 false、FTM 值 — 三方 cc=0 run=0，输出 `10 105 1 0 1|1|201811`（md5 caafc289d6753ef872ad3141d117d268）一致。

**反例 neg_runtime_as_constexpr.cpp**（常量求值中 is_constant_evaluated 返回 true，故 `static_assert(f()==0)` 必失败）三方都 cc=1 拒绝。

**判定：支持**。
