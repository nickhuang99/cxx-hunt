# p2609r3-relaxing-ranges — 判定: DIFF

**特性**：P2609R3「DR20: Relaxing Ranges Just A Smidge」（C++23, DR against C++20）
**为什么引入**：把 indirect callable concepts 与 `iter_common_reference_t` 里用 `iter_value_t<I>&` 的地方改写成 exposition-only 的 `indirect-value-t<I>`（对 `projected` 即投影结果的 prvalue），修复 projection 产出 move-only rvalue 时 `indirectly_unary_invocable` 误判为 false 的问题。cppreference `iterator/indirectly_unary_invocable.html`（示例头注释「error (evaluated to false) until P2609R3」）、`iterator/iter_t.html` DR 表 P2609R3、`iterator/indirect_unary_predicate.html` DR 表；ISO [iterator.indirectcallable] / [indirectcallable.traits]（`indirect-value-t`）；__cpp_lib_ranges 202302L。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**（cppreference 示例）：`W`（copy-deleted、move-only），`wrap(i) -> W{i}`，`print(W w)`，`using Proj = std::projected<vector<int>::iterator, decltype(wrap)>; static_assert(std::indirectly_unary_invocable<print, Proj>);` → **gcc cc=0、clang cc=0；ftlc cc=1：`error: static assertion failed`**（repro_min.cpp 同，仅保留必要上下文）。分解探针（临时）：ftlc 下 `indirectly_readable<Proj>=1, copy_constructible<print>=1, invocable<print&, iter_value_t<Proj>&>=0, invocable<print&, iter_reference_t<Proj>>=1, common_reference_with<...>=0, indirectly_unary_invocable<print,Proj>=0`；gcc/clang 全 1。

FTM 探针：ftlc `__cpp_lib_ranges 201911L`，gcc=clang=202302L（P2609R3 把宏升到 202302）—— 宏值旧属 #701，但**此处的语义缺失是新的**。
根因（ftlc 源码 04df8fc）：`src/rt/prelude/ranges.hpp:121-126` `indirectly_unary_invocable`/`indirect_unary_predicate` 仍用 `iter_value_t<I>&` / `iter_value_t<I>` 而非 `indirect-value-t<I>`（对 `projected` 未特化）；`src/rt/prelude/type_traits.hpp:890` `iter_common_reference_t<I> = common_reference_t<iter_reference_t<I>, iter_value_t<I>&>` 也未换成 `indirect-value-t<I>`（正是 cppreference `iter_t.html` DR 表所述的两处）。
**判定：DIFF**（gcc=clang 接受、ftlc 拒绝 cppreference 示例 → 候选 bug；issue-draft.md，GitHub 查重无对应）。
