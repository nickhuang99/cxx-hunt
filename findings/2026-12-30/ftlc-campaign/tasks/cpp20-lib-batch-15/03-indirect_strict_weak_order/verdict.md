# 03-indirect_strict_weak_order — std::indirect_strict_weak_order

**判定：DIFF**

- **feature**：std::indirect_strict_weak_order · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirect_strict_weak_order
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirect_strict_weak_order.html`；ISO [iterator.concept.indirectcallable]（`indirect_binary_predicate` / `indirect_equivalence_relation` / `indirect_strict_weak_order` 要求 F 对 I1、I2 的 **4 种组合**（indirect-value-t↔iter_reference_t 的笛卡尔积）都满足 predicate/relation；C++20 原文写 `iter_value_t<I>&`，P2609R3 改为 `indirect-value-t<I>`）。
- **为什么引入**：strict_weak_order 的间接版本：F 在 I1/I2 的 4 种值/引用组合上都是严格弱序，sort/merge 等算法的约束来源。
- **用例**：`case.cpp` — positive: ranges::less on int*/long*; negative: void predicate; DIFF probe: Pure 对 ByVal = gcc/clang 0, ftlc 1
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc/clang out `less_ptr=1 less_ptr_long=1 vpred=0 pure_int=1 pure_byval=0|` md5 d3c0b060ab6857bfdbd51da2855e7404；ftlc out `less_ptr=1 less_ptr_long=1 vpred=0 pure_int=1 pure_byval=1|` md5 3ac14900a00212cfdf291c5325e2cdc1；run_same=false。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
- **DIFF 详情**：`repro_min.cpp` 最小复现（`Pure` 谓词只接受「同为左值引用或同为纯右值」两个实参 + 解引用返回 prvalue 的迭代器 `ByVal`）：gcc/clang 判 `std::indirect_strict_weak_order<Pure, ByVal, ByVal>` = **0**，ftlc 判 **1**（过于宽松）。ftlc 源码 `src/rt/prelude/type_traits.hpp:1066`（`indirect_binary_predicate`）/ `ranges.hpp:127-131`（`indirect_equivalence_relation`、`indirect_strict_weak_order`）只写了 `predicate<F&, iter_reference_t<A>, iter_reference_t<B>>` 一个组合，缺 `indirect-value-t` 与 `iter_reference_t` 的另外 3 个组合（`type_traits.hpp:1068` 的 `indirectly_comparable` 走同一路径）。查重见 `dedup-search.txt`、`issue-draft.md`（HP 复核后再提，与新 issue 候选 01 同根因，合并一条）。
