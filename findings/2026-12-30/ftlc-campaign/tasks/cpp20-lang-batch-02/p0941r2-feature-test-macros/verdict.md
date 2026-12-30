# p0941r2-feature-test-macros — 判定: DIFF

**feature**: Integrating feature-test macros
**paper**: P0941R2

**特性**：P0941R2「Integrating feature-test macros」（C++20）。**为什么引入**：把特性测试宏（`__cpp_*`）与 `<version>` 纳入标准（cppreference `feature_test.html`）。

**case.cpp**：引入 `<version>`，打印 `__cpp_char8_t`/`__cpp_constexpr`/`__cpp_lib_is_constant_evaluated`/`__has_include(<version>)` — 三方 cc=0 run=0，但 ftlc 输出 `char8_t=202207 constexpr=201304 ice=201811 has_version=1`（md5 9194e4685911a558ff2c9272b8784440）vs gcc=clang `... constexpr=202002 ...`（md5 6da2d487ec07215a3535cf7c198af87f）。

**查重**：GitHub search → #701 open「`<version>`: 43 feature-test macros are not defined and 15 have an older value」→ **已知 #701，不重报新 issue**（`issue-draft.md` 记录）。

**判定：DIFF**（FTM 宏值差异，已知 #701）。
