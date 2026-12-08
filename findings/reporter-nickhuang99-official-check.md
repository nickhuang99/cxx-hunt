<!-- doc-class: normative -->
# 用 Bugzilla 官方 reporter 列表检验我此前的 bug 判定

**日期**：2026-12-08
**触发**：operator 指出"你在 bugzilla 看到 open bugs reported by me 吗？这个给你所有的列表，
这个是你入门的学习。检验之前你的工作。"
**数据源**：`rest/bug?reporter=nickhuang99@hotmail.com`（34 条，官方权威）

## 一、官方全量统计

报告总数 **34**，状态分布：
- RESOLVED 23（FIXED 10 / DUPLICATE 8 / INVALID 4 / WORKSFORME 1）
- **OPEN 11**：UNCONFIRMED 4 + NEW 6 + ASSIGNED 1

## 二、open 的 11 条（这是"reported by me 的 open bugs"完整答案）

| id | 状态 | keyword | 创建日 | summary |
|---|---|---|---|---|
| 102235 | UNCONFIRMED | — | 2021-09-07 | array not decay to pointer for template function parameter |
| 102410 | UNCONFIRMED | — | 2021-09-20 | parameter pack expansion twice with default parameter |
| 102624 | NEW | c++-lambda, ice-on-valid | 2021-10-05 | lambda-uneval11.C causes cc1plus segfault |
| 102721 | NEW | c++-lambda, rejects-valid | 2021-10-12 | out-of-line member fn + lambda in unevaluated context |
| 102728 | NEW | c++-lambda, rejects-valid | 2021-10-13 | requires stmt fails lambda in unevaluated context |
| 102735 | ASSIGNED | — | 2021-10-13 | privatization-1-compute.c XFAIL and PASS |
| 104091 | NEW | diagnostic | 2022-01-18 | meaningless error "'auto' not allowed in alias declaration" |
| 104113 | NEW | diagnostic, FIXME | 2022-01-19 | invalid template arg causes misleading error |
| 104255 | NEW | rejects-valid | 2022-01-26 | parsing function signature fails with function parameter |
| 104358 | UNCONFIRMED | c++-lambda, rejects-valid, wrong-code | 2022-02-03 | signature of template fn with template lambda |
| 119880 | UNCONFIRMED | — | 2025-04-21 | fwide must be called before/after std::wcout |

## 三、我此前判定的检验结果 —— 抓出两个实质错误

### 错误 1（严重）：104091 / 104113 被我误判为"ICE 已修复"

我在 `gcc-pr-verification.md` 写：
> "PR104091 已修复（不再 ICE，改为规范报错）"

**这是双重错误**：
1. **品类错**：104091 官方 keyword 是 `diagnostic`，summary 明写 "meaningless error message"，
   报告原文（我本人 2022-01-18 留言）是 "-std=c++20 gives meaningless error message of
   'auto' not allowed in alias declaration"。它**从来就不是 ICE**。104113 同理（`diagnostic`，
   "error message is very misleading"）。我拿它们当 ICE 判，是因为我把目录里的
   `104091.cpp`（别的用例）当成了这个 PR 的复现。
2. **状态错**：官方状态至今 NEW。我 2026-12-08 用官方评论里的原始用例实测 GCC16.2：
   - 104091 → 仍报 `'auto' not allowed in alias declaration`（与 2022 年一模一样，问题原封不动）
   - 104113 → 现报 `'tttt' was not declared in this scope`（比当年的"cannot convert to int"略好，但仍 NEW）

**正确结论**：104091 **未修复**（diagnostic 问题至今存在）；104113 部分改善但未关闭。

### 错误 2（口径）：101402 我说"已修复"，代码确实修了但官方状态是 DUPLICATE

- 官方：`RESOLVED/DUPLICATE`，dupe_of=51851
- commit `79802c5dcc0`（Jason Merrill 2021-09-28）确实修了，message 明写 `[PR101402]` 且致谢
- 我本人 2021-08-23 留言："51851 已修但这个问题没修，建议改回 NEW"——但维护者修完后没改状态
- **正确表述**：代码层面已修（有 commit + 回归测试），但 bug 状态仍是 DUPLICATE，从未回开。

### 检验吻合的部分（我对的）

| PR | 我的判定 | 官方状态 | 吻合 |
|---|---|---|---|
| 102624 | 未修，仍 ICE | NEW / ice-on-valid-code，last_change 2026-12-08（我的评论） | ✓ |
| 99505 | 四通道全崩、未修 | NEW / ice-on-invalid-code | ✓ |
| 102721 | 未修（闭包类型身份） | NEW / rejects-valid | ✓ |
| 102728 | 未修（rejects-valid，等价写法矛盾） | NEW / rejects-valid | ✓ |
| 104255 | 未修 | NEW / rejects-valid | ✓ |
| 104358 | 无法单独判定 | UNCONFIRMED / rejects-valid+wrong-code | 大致吻合（未确认） |

## 四、这次"入门学习"的真正收获

1. **官方 reporter 列表是检验自己工作的黄金标准**——比我自己维护的"40 bug 表"可靠得多。
   我自己那张表把 diagnostic bug 和 ICE 混在一起统计，导致 104091/104113 误判。
2. **看 keyword 判品类**：`ice-on-valid-code` / `ice-on-invalid-code` / `rejects-valid` /
   `diagnostic` 是官方分类，比我自己从输出猜"是不是 ICE"可靠。
3. **状态字段 ≠ 代码行为**：101402 代码修了但状态 DUPLICATE；104091 状态 NEW 且问题真还在。
   两者都要"状态 + 原始用例实测"双验证，不能只看一面。
4. **用报告者原始留言里的用例复现**，不用目录里同名的其他用例——我这次就是被
   `104091.cpp`（别的用例）误导，才把 diagnostic bug 当成 ICE。

## 五、修正动作

- [x] 本文件记录两处错误 + 六处吻合
- [ ] 回头修订 `gcc-pr-verification.md` 里 104091/104113/101402 的表述（标注更正）
- [ ] 记忆更新：104091/104113 是 diagnostic 非 ICE，我此前误判
