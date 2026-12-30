# 编号口径对账（2026-12-30，PM 指出后实测）

PM 指出：「累计 12 条新 issue #1361–#1370」——编号区间只有 10 条。

## 实测（GitHub API，creator=nickhuang99，created 2026-12-30）
- 今日（12-30）nickhuang99 新建 issue 共 **119 条**（编号 1233–1370，含 10-29/30 之前波次与补发）
- 新 campaign 8 批（cpp17-lib-batch-05/06/07、cpp23-lib-batch-06/07/08、cpp11-batch-06、cpp26-lib-batch-05）产出的新 issue = **10 条**：#1361 #1362 #1363 #1364 #1365 #1366 #1367 #1368 #1369 #1370
- 纠正此前"12 条"的写法：10 条 issue / 12 个缺陷（合并见下表 #1368 与 #1370）
- **缺陷条数 12**：#1368 含 2 个缺陷（chunk_view common_range + inner sized_range），#1370 含 2 个缺陷（vector CTAD {1,2.0} 拒 / {2.0,1} 收）→ 10 issue / 12 缺陷
- 口径订正后今日累计：85（至 #1360）+ 10 = **95 条 issue**

## 逐条归属
| issue | 批次 | 缺陷 |
|---|---|---|
| #1361 | cpp17-lib-batch-06 (memory) | uses_allocator<flat_*> |
| #1362 | cpp17-lib-batch-06 (memory) | vprint_*_buffered |
| #1363 | cpp17-lib-batch-06 (memory) | range_formatter requires |
| #1364 | cpp17-lib-batch-05 (filesystem) | filesystem_error copy ctor 非 noexcept |
| #1365 | cpp17-lib-batch-05 (filesystem) | std::chrono::is_clock 泄漏进 C++17 |
| #1366 | cpp23-lib-batch-06 (ranges) | std::ranges::elements_of 不可命名 |
| #1367 | cpp23-lib-batch-06 (ranges) | enumerate_view 误判 common_range |
| #1368 | cpp23-lib-batch-06 (ranges) | chunk_view common_range + inner sized_range（2 缺陷） |
| #1369 | cpp17-lib-batch-07 (container) | set/multiset/multimap 缺 4 参推导指南 |
| #1370 | cpp17-lib-batch-07 (container) | vector CTAD 异构 braced list（拒 {1,2.0} / 收 {2.0,1}，2 缺陷） |

> 说明：#1361–#1363 属更早一轮新 campaign 的首批（cpp17-lib-batch-06 memory），本文件一并列出；PM 提到 12 中的 2 条差额即 #1368 与 #1370 各自的第二缺陷。
