# 01-join-with-view-iterator - std::ranges::join_with_view<V,Pattern>::iterator

**判定：DIFF**

- **feature**：std::ranges::join_with_view<V,Pattern>::iterator（P2441R2）
- **page**：cppreference `en/cpp/ranges/join_with_view/iterator.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_with_view/iterator.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 7d7d56defd6b | `deref=ab-c back=- | bidi=1 fwd=1 dflt=1 valsize=1\nscan=8 eq_begin_end=0\nconst_deref=a\n` |
| clang | 0 | 0 | 7d7d56defd6b | `deref=ab-c back=- | bidi=1 fwd=1 dflt=1 valsize=1\nscan=8 eq_begin_end=0\nconst_deref=a\n` |
| ftlc | 1 | None | - | `` |
- ftlc error: `/home/nick/workspace/01a2c6a1-6952-7905-9679-b552ac8a1b9c/findings/2026-12-30/ftlc-campaign/tasks/lib-018/01-join-with-view-iterator/case.cpp:28:47: error: cannot convert '__join_with_it<std::string*, __ranges_single_view<char>>' to '__join`
- **三方同输出**：false
- **备注**：ftlc cc=1: join_with_view::iterator has no converting ctor iterator<!Const> -> iterator<Const> (ranges::const_iterator_t<join_with_view> init fails); gcc=clang cc=0 run identical -> NEW candidate (issue-draft)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

## DIFF 材料
- 最小复现：`min/repro_join_with_const_iterator.cpp`（= `min/repro_min.cpp`），`probe_join_with_const_iterator.cpp`
  - gcc: cc=0 out `deref=a eq=0`; clang: cc=0 out `deref=a eq=0`; ftlc: cc=1 `cannot convert '__join_with_it<std::string*, __ranges_single_view<char>>' to '__join_with_it<std::string*, const __ranges_single_view<char>>'`
- 根因：`src/rt/prelude/ranges.hpp:1920-1981` `__join_with_it<O,P>` 没有 `P` → `const P` 的转换构造（标准 [range.join.with.iterator]/2 `iterator<!Const> -> iterator<Const>`）
- 查重：`dedup-search.txt`（join_with_view → 仅 #803 适配器物化，无关；其余 0）
- `issue-draft.md`：NEW candidate（与 02 同根因合并）
