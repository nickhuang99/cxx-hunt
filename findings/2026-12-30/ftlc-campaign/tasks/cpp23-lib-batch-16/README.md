# cpp23-lib-batch-16 — FTLC C++23 container members (20 features)

三方实测: ftlc 0.5.5 (FTLC_NOCACHE=1) / gcc 16.2.0 / clang 23.1.7，统一 `-std=c++23 -O0`，Linux 5.15.0-185-generic。
汇总: `batch-result.tsv`（20 行 × 9 列，无表头：feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note）。

## 判定分布
- 支持 15：forward_list::prepend_range (x2), multimap::insert_range (x2), sorted_unique_t, priority_queue::push_range, priority_queue (dtor/from_range/swap/uses_allocator), unordered_multiset::insert_range (x2), flat_set/flat_multiset 的 operator==, swap, erase_if
- 拒绝 1：push-range-edge（三方 cc=1，非法用例确认）
- DIFF 4：pq-formatter（ftlc cc=1, incomplete tuple_size）→ 同 known #1400；formatter-std（formattable=0）→ known #1400；flat-set-uses-allocator、flat-multiset-uses-allocator（uses_allocator=0）→ known #1361

## 已知 issue 映射
- #1400 C++23: std::formatter / std::formattable for the container adaptors (std::queue/stack/priority_queue) missing (P2286R8)
- #1361 C++23: std::uses_allocator<flat_*<...>, Alloc> is false (no specialization for flat containers)
无新 issue 行（DIFF 全部命中已有 issue，查重记录见各 DIFF 目录 dedup-search.txt / issue-draft.md）。
