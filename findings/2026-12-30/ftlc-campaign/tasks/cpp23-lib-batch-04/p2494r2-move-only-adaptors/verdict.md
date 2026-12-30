# p2494r2-move-only-adaptors — 判定: DIFF

**特性**：P2494R2「Relaxing range adaptors to allow for move-only types」（C++23）
**为什么引入**：把 range adaptor 的 `copyable-box` 换成 `movable-box`，使适配器（如 transform_view 的 F）可以持有 move-only 的函数对象/谓词，不再要求整体可复制。cppreference `feature_test.html` `Relaxing range adaptors to allow for move-only types 202207L P2494R2`、`ranges.html` helper items `copyable-box (until C++23) / movable-box (C++23)`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：move-only 的 `Mo` 作为 `views::transform` 的 F（`iota(1,4)|transform(Mo{10})` 求和 36）+ `vector<unique_ptr<int>>|transform` 求和 3；三方 cc=0、run_rc=0、输出 `36 3` 逐字节相同（md5 e159545fd18b402065f36446a9ee4fee）。
**边界/反例 neg_move_only_predicate.cpp**：move-only lambda（捕获 unique_ptr）作 `std::ranges::filter_view` 的 Pred。P2494R2 只放宽了 movable-box，**没有**放宽 `indirect_unary_predicate` 的 `copy_constructible<F>`（[iterator.indirectcallable]，[range.filter.view] 签名 `template<input_range V, indirect_unary_predicate<iterator_t<V>> Pred>`）→ gcc cc=1、clang cc=1 拒绝；**ftlc cc=0 且运行输出 `7`**（ftlc prelude ranges.hpp:3050 的 `__ranges_filter_view` 约束只检查 `invoke(p,r) -> convertible_to<bool>`，缺 `copy_constructible`/`predicate`）。

根因（ftlc 源码 04df8fc）：`src/rt/prelude/ranges.hpp:3049-3051` `__ranges_filter_view` 的 requires 仅 `__ftl_view_param<V> && __ranges_input_range<V> && is_object_v<P> && requires(P& p, ...){ invoke(p,r) -> convertible_to<bool> }`，未用 `indirect_unary_predicate`。
**判定：DIFF**（gcc=clang 拒绝、ftlc 接受并运行 → 候选 bug；issue-draft.md）。
