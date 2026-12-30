# cpp23-lib-batch-07 — FTLC C++23 library members three-way measured (20)

Batch 07 from `../cpp23-lib-batch-07.features.txt` (20 rows, flat containers / mdspan /
ranges-aware container insertion / sorted_equivalent).
Three-way: ftlc 0.5.5 (`FTLC_NOCACHE=1`) / gcc 16.2.0 / clang 23.1.7 (gcc16 headers), `-std=c++23 -O0`.

## Summary (20 features)
- 支持: 19
- DIFF: 1 — `flat-multimap-uses-allocator` (`std::uses_allocator<std::flat_multimap<...>, Allocator>` == 0 in ftlc, 1 in gcc/clang)
- 拒绝: 0
- ftlc-unsupported: 0
- Known #701 (not re-reported): `__cpp_lib_flat_set`, `__cpp_lib_flat_map`, `__cpp_lib_mdspan`,
  `__cpp_lib_containers_ranges` undefined in ftlc; `__cpp_lib_ranges` 201911L vs 202302L;
  `__cpp_lib_concepts` 202002L vs 202207L.

## Layout
- `<slug>/{case.cpp,cmd.txt,result.txt,verdict.md}` — per feature.
- DIFF dir `flat-multimap-uses-allocator/` additionally has `min/min.cpp`, `min.cpp`, `dedup-search.txt`, `issue-draft.md`.
- `run3x.sh` three-way runner; `runall.sh` runs all 20 into a fresh `mktemp -d /tmp/ftlc-worker-XXXXXX` sandbox.
- `batch-result.tsv` — 20 rows, 9 columns, no header:
  `feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`

## Slugs ↔ feature list (order of features.txt)
| # | feature | slug |
|---|---|---|
| 1 | flat_set | flat-set |
| 2 | flat_multiset | flat-multiset |
| 3 | flat_map | flat-map |
| 4 | flat_multimap | flat-multimap |
| 5 | mdspan | mdspan |
| 6 | layout_left | layout-left |
| 7 | layout_right | layout-right |
| 8 | layout_stride | layout-stride |
| 9 | default_accessor | default-accessor |
| 10 | set::insert_range | set-insert-range |
| 11 | insert_range (set) | insert-range-set |
| 12 | multiset::insert_range | multiset-insert-range |
| 13 | insert_range (multiset) | insert-range-multiset |
| 14 | operator==/operator<=> (flat_multimap) | flat-multimap-operator-cmp |
| 15 | std::swap(std::flat_multimap) | flat-multimap-swap |
| 16 | erase_if(std::flat_multimap) | flat-multimap-erase-if |
| 17 | std::uses_allocator (flat_multimap) | flat-multimap-uses-allocator |
| 18 | sorted_equivalent / sorted_equivalent_t | sorted-equivalent |
| 19 | vector::assign_range | vector-assign-range |
| 20 | vector::insert_range | vector-insert-range |

## Environment
ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8 / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic.
clang23 needs `-nostdinc++ -isystem .../include/c++/16.2.0 ... -L.../lib64 -lstdc++` (host default libstdc++ is 12).
