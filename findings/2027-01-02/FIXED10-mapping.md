# suite FIXED=10 九条 case ↔ issue 对号（2027-01-02 08:2x CST，HP 应 PM 08:08 令）

前提（已核，commit 5153d65f7 / 8c0de6b20）：FIXED=10 在 0.5.7 就成立（RETEST-057.md:22），0.5.8→0.6.2 五份 baseline TSV 的 FIXED 集合逐条相同 → **不是 0.6.2 修的**。PM 已对号 #1235（`cpp11-batch-01/n2255-type-traits`，SUMMARY.md:45 映射）。

## 9 条 case 逐条（源文件 + 该 case 的 issue-draft.md 对号 + issue API 现态）

| # | case_id | 该 case 的 issue-draft 归属 | issue | 现态（API 实测） |
|---|---|---|---|---|
| 1 | cpp23-lib-batch-10/basic_string-assign_range | draft「std::basic_string::*_range rejects a std::ranges::subrange」= **#1376**（6 行同根） | #1376 | **open**（未关） |
| 2 | cpp23-lib-batch-10/assign_range | 同上 #1376 | #1376 | open |
| 3 | cpp23-lib-batch-10/append_range | 同上 #1376 | #1376 | open |
| 4 | cpp23-lib-batch-10/replace_with_range | 同上 #1376 | #1376 | open |
| 5 | cpp23-lib-batch-12/17-forward | draft「std::forward<const T&>(x) yields const T（reference dropped）」= **#1387**（repro_min.cpp 与 #1387 最小复现逐字同） | #1387 | **open** |
| 6 | cpp23-lib-batch-13/08-queue-formatter | draft「formatter<queue/stack/priority_queue> missing」= **#1400** | #1400 | **closed** 2026-12-30T21:57:35Z |
| 7 | cpp23-lib-batch-13/10-std-formatter-queue | draft 注明 merged into 08-queue-formatter → #1400 | #1400 | closed 同上 |
| 8 | cpp23-lib-batch-16/pq-formatter | draft 首行「KNOWN #1400 (no new issue)」 | #1400 | closed 同上 |
| 9 | cpp26-lib-batch-02/p2870r3-remove-reserve-noarg | 无 issue-draft.md；verdict 写「**支持**」= 这是 0.5.7 按 P2870R3 正确移除 reserve() 无参重载的行为变更，**不是我们报的 issue**；baseline_rc=1 是老基线 | 无 | — |

## 结论
- 9 条里 **8 条能对到 issue 号**：#1376（4 条）、#1387（1 条）、#1400（3 条）；第 9 条（p2870r3）不是 issue（标准行为变更，verdict=支持）。
- 三处 issue 现态：#1376 open、#1387 open（compile rc 仍 1，0.6.2 未修）；#1400 **closed**（2026-12-30T21:57:35Z，= 0.5.7 发布后由修复关闭，与 RETEST-057「0.5.7 修好 #1400」一致）。
- 所以「FIXED=10」= #1235（已对号）+ #1400（3 条 case，closed 已被修）+ #1376（4 条 case）+ #1387（1 条 case）+ p2870r3（非 issue）= 1+3+4+1+1 = 10。**但 #1376 / #1387 现态 open、0.6.2 rc 仍 1**：它们的 suite case 之所以显示 FIXED，是因为 case 文件只覆盖「子集/边界」路径（case.cpp 里 subrange 段/forward 的 static_assert 之外部分），对老基线 rc=1 变了 rc=0，而 issue 主复现仍失败。**不是 0.6.2 修的，也不是完整修好** —— 记账时 #1376/#1387 仍应记 open。
- 复核命令：`awk -F'\t' '$4=="FIXED"{print $1}' suite/baseline/run-0.5.8-official.tsv ... run-0.6.2-official.tsv` 五份集合相同；每条 case 的归属见各 tasks/<case>/issue-draft.md。
