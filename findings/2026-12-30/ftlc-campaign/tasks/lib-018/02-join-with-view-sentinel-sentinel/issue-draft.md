# Issue draft — `join_with_view::sentinel` has no converting ctor from `sentinel<!Const>` (C++23)

**状态**：草稿 — 与 `../01-join-with-view-iterator/issue-draft.md` 同一根因（`__join_with_it` 无 const 变体转换构造），合并在 01 的草稿里，不单独提。
**查重**：`join_with_view+sentinel` → 0；`join_with_view+const_sentinel` → 0。
**Minimal repro**：`min/repro_join_with_const_sentinel.cpp` (`std::ranges::const_sentinel_t<decltype(jw)> cs = jw.end();` over `forward_list<string> | views::join_with('-')`).
ftlc cc=1（`cannot convert '__join_with_it<...>' to '__join_with_it<..., const __ranges_single_view<char>>'`）；gcc/clang cc=0 stdout `begin_eq=0`。
标准：cppreference `ranges/join_with_view/sentinel/sentinel.html` 构造重载 (2)（[range.join.with.sentinel]/2）。
