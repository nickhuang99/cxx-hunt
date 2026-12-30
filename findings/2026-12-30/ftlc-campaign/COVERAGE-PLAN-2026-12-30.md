# 覆盖率与 fix 阶段规划（HP 2026-12-30 18:30）

口径：全部数字来自 `tasks/*/batch-result.tsv`（92 个 batch，1646 条 verdict 行）与 `matrix/cpp*-raw.tsv`；
可复算命令：`python3 tools/lang-coverage.py`（语言）、`python3 tools/lib-untested.py [--list]`（库成员页）。

## 1. 当前进度（version × lang/lib）

语言（cppreference compiler_support 语言表逐条，已 100% 测完）：

| version | 语言特性 | 已测 | 未测 | 支持 | DIFF | 其它 |
|---|---|---|---|---|---|---|
| C++11 | 45 | 45 | 0 | 32 | 13 | 0 |
| C++14 | 12 | 12 | 0 | 6 | 6 | 0 |
| C++17 | 39 | 39 | 0 | 28 | 11 | 0 |
| C++20 | 69 | 69 | 0 | 51 | 17 | 1 unsupported |
| C++23 | 43 | 43 | 0 | 31 | 8 | 2 unsupported + 2 gcc=ftlc |
| C++26 | 29 | 29 | 0 | 10 | 17 | 1 unsupported + 1 拒绝 |
| 合计 | 237 | 237 | **0** | 158 | 72 | 7 |

库（两层）：cppreference 库章节表 350 章（6/25/55/79/103/82），名对名已测 288 章；**成员页级**（cppreference "since" 抓取 6 版成员页 3672 页：1376/89/417/963/577/250）已测 1691，**未测 1981**（1020/24/130/440/179/188）→ 还需 100 个 20 成员 batch。
库 verdict 行 1409：支持 1055 / DIFF 304 / unsupported 24 / 拒绝 26。

## 2. ETA
- 语言：**已 100% cover（0 剩余，0 batch）**。6 个版本全部测完。
- 库：剩 100 batch。实测节拍：8 worker 并行 ≈ 每 15–25 分钟一轮 8 batch → 100 batch ≈ **4–6 小时**（今晚起跑、12-31 凌晨收口）。
- 未测清单不是 cppreference 章节表逐行减到底：章节表粗（一个章节常含几百成员），**成员页级**才是可执行清单（`tools/lib-untested.py --list` 输出 C++NN<TAB>cpp/page）。cppreference 未列而标准/DR 有的维度过大，不在本轮扩面。

## 3. fix 阶段规划（nick 重点）
- 转入条件：语言 100% 已满足；库剩 100 batch 与 fix **并行**（fix 不占 worker 位，HP 亲自做）。
- fix 对象三类：①根因清楚的已提 issue（#1202 digraph、#1203 static_cast→vector、#1204 two-phase lookup 已有补丁）；②maintainer 新版本关闭/修好的复测（0.5.6 已重测 148 条 → 修好 5 / 回归 1）；③向上游交补丁（PR 或 issue 内 patch）。
- 分工：**HP 做根因+补丁**（读源码、改补丁、自举 31s + 51-train 回归，train diffs=0 才出），**worker 做复现+回归验证**（一条 bug 一个 task：拿 HP 补丁跑全量 148 issue 回归 + 该 bug 的最小复现）。机械类（约束缺失 #1044/#1142/#1579 型）可整类打包给 worker 做，HP 审。
- 吞吐估计：1 个补丁 ~30–60 分钟（含自举+回归）→ HP 一天 **3–5 个真补丁**；worker 验证 ~20 条/天/worker。
- 已做的 3 个补丁：**均已作为 issue comment 贴出补丁文本**（#1202 comment 8202940920、#1203 comment 8203086671、#1204 comment），**未开 PR**；建议等 maintainer 回应后再由 PM 批准开 PR（不署 nick 名，用 nickhuang99 账号）。

## 4. 12-31 三条计划（带验收数字）
1. 库 member-level 100 batch 全部跑完并逐条 HP 验收（目标：未测 1981 → 0，新 issue 归档）。
2. fix 线：对 root-cause 明确的 issue 至少交 3 个补丁（自举 + 51-train diffs=0），其中 ≥1 个以 PR 形式提交（PM 放行后）。
3. 复测线：新 release（若出）全量 148 issue 重测，写修复/回归表。

## 附：对账
- #1580 是第三方 Raimo33（2026-12-30T10:17:34Z）提的，不计我方；我方今日（nickhuang99 created:2026-12-30）API 现数 182（最新 #1581/#1582）。
