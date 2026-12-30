# 03-enumerate-view-iterator-operator-cmp - enumerate_view::iterator::operator== / operator<=>

**判定：DIFF**

- **feature**：enumerate_view::iterator::operator== / operator<=>（P2164R9）
- **page**：cppreference `en/cpp/ranges/enumerate_view/iterator/operator_cmp.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/enumerate_view/iterator/operator_cmp.html`
- **标准**：-std=c++23

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | 0247c88c9580 | `eq0=1 ne0=0 eq1=0 ne1=1\nlt=1 le=1 gt=0 ge=0 cmp=1 cmp2=1\nadv_cmp=1 eq_self=1\niterator_concept=1 iterator_category=1\n` |
| clang | 0 | 0 | 0247c88c9580 | `eq0=1 ne0=0 eq1=0 ne1=1\nlt=1 le=1 gt=0 ge=0 cmp=1 cmp2=1\nadv_cmp=1 eq_self=1\niterator_concept=1 iterator_category=1\n` |
| ftlc | 0 | 0 | cd7320bc32fc | `eq0=1 ne0=0 eq1=0 ne1=1\nlt=1 le=1 gt=0 ge=0 cmp=1 cmp2=1\nadv_cmp=1 eq_self=1\niterator_concept=0 iterator_category=0\n` |
- **三方同输出**：false
- **备注**：ftlc: enumerate_view::iterator lacks the nested iterator_concept / iterator_category typedefs ([range.enumerate.iterator] Member types); gcc=clang=1 -> NEW candidate (issue-draft)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；ftlc 源码 HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。

## DIFF 材料
- 最小复现：`min/repro_enumerate_iterator_concept.cpp`，`probe_enumerate_iterator_concept.cpp`
  - gcc/clang: cc=0 out `concept=1 category=1`; ftlc: cc=0 out `concept=0 category=0`
- 根因：`src/rt/prelude/ranges.hpp:1100-1126` `__enumerate_it` 无 `iterator_concept` / `iterator_category` 嵌套类型（标准 [range.enumerate.iterator] Member types）
- 查重：`dedup-search.txt`（0 命中）；`issue-draft.md`：NEW candidate
- 注：cmp 本身（`==`/`!=`/`<`/`<=`/`>`/`>=`/`<=>`）三方一致，DIFF 来自嵌套类型探针。
