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


## 订正（2026-12-30 15:2x，PM 指出后 API 现查）
- PM 现查 GitHub API：`repo:rysana-os/ftlc is:issue author:nickhuang99 created:2026-12-30` = **133 条**（全仓今日新建 152，最新 #1384，全仓 open 876 / closed 508）
- HP 复核同一条 API（search/issues，per_page=100 翻页枚举）：author=nickhuang99 created:2026-12-30 = **133**，编号 1233–1384，is:pr = 0
- 与我此前「85（至 #1360）+10+14=109」的分段不一致：此前「85」是错的（#1361 以下实际 **109** 条）
- 正确分解：**109（#1233–#1360，今日早前全部波次与补发） + 10（#1361–#1370 新 campaign 8 批） + 14（#1371–#1384 第二波 8 批）= 133**（逐边相等）
- 今天总数口径：**133 条 issue（今日新建，author=nickhuang99）**，取数 API：`https://api.github.com/search/issues?q=repo:rysana-os/ftlc+is:issue+author:nickhuang99+created:2026-12-30`

## 收尾定稿（2026-12-30 17:0x，API 现查）
- `repo:rysana-os/ftlc is:issue author:nickhuang99 created:2026-12-30` → **159 条**（全 open，closed=0；API 三次现查 16:4x）。
- 拆分（API 枚举连续区间，合计 159 ✓）：早期 109 + 新 campaign 10 + 第二波 14 + 第三波 16 + 第四波 10 = 159（#1395 为 durjay、#1408–#1412 为他人；更正此前「第三波 15/第四波 12」之误，#1400/#1401 属第三波）。
- 0.5.6 复测（HP，commit 32308e3）：148 条正文首个代码块重编 → **状态变化 6 条**：修好 5（#1297 #1376 #1377 #1378 #1379）、回归 1（#1332）、其余 142 不变。
- 详细清单见 `CLOSING-2026-12-30.md`。
