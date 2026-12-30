# fix 规范落地回执（PM 转 nick 三点：guard / PR / 随时 pull）

## 1) 每个 bug 必带 guard —— 已做
- 新增 `regression/`（cxx-hunt，本目录）：
  - `regression/cases/1202-digraph-include.cpp`、`1203-static-cast-vector.cpp`、`1204-two-phase-lookup.cpp`（= 三个 issue 的最小复现）
  - `regression/registry.tsv`（列：case_id / issue / path / flags / before_ftlc / after_ftlc / gcc / clang / note）
  - `regression/run-regression.sh [FTLC_BIN]` —— 实跑三编译器 rc 对照 registry
- 实测：`./regression/run-regression.sh`（默认 /tmp/ftlc-0.5.6/build/stage1-fix）→ **PASS 3 fail 0**
- 规范写入 PLAN.md §19：每补丁必附 before/after 实跑、gcc/clang 同 rc、自举 stage1→stage2 字节相同、51-train diffs=0。

## 2) PR —— 实测**开不了**（不是没试）
- `GET /repos/rysana-os/ftlc` → `has_pull_requests: false`、`permissions: {pull: true, push: false}`
- `POST /repos/rysana-os/ftlc/pulls` → **HTTP 404**（body: Not Found）
- 网页 https://github.com/rysana-os/ftlc/pulls 200，页面 JSON：`"newPullRequest": {"disabledReason": "Pull request creation is restricted"}`
- `GET /repos/rysana-os/ftlc/pulls` → 404；`search is:pr` → total_count 0
- token 用户 nickhuang99，对 rysana-os/ftlc 只读（push=false）→ fork 后 PR 也被 `has_pull_requests=false` 挡
- 所以走 issue comment 贴补丁+用例：已把 0.5.6 基线重打的 #1202、#1203 补丁 + guard 用例 + before/after 表各贴一条评论
  （comment 8218280064 / 8218280485）。#1204 partial patch 在 0.5.6 上 patch 冲突（sema_overload.cpp 行号移位），待 rebase 再贴。

## 3) 随时 pull 新代码 —— 已做
- 上游 0.5.6 = commit 825858951bcc5445ef3fbf75196cb153b28b83dc（2026-12-30T07:46:41Z），本地克隆 /home/nick/work/ftlc-upstream（branch `fixes-0.5.6`），0.5.5 树 /tmp/rysana-os-ftlc-04df8fc 并存不动。
- 0.5.6 基线重打补丁：#1202（main.cpp prescan）+ #1203（parse_exprs.cpp 1 行）在 0.5.6 上 `git apply` 干净 → 自建编译器 stage1-fix 15.2s、stage1-fix→stage2-fix **字节相同**、51 train diffs=0、两 guard before=1→after=0、gcc/clang=0。
  （0.5.5 上 #1202/#1203 的 before rc=1 too；#1204 在 0.5.6 需 rebase。）
- 30 分钟上游检查：`ftlc-upstream-watch.timer`（systemd --user，OnCalendar=*:0/30）→ 跑 `/home/nick/.gopi/ftlc-upstream-watch.sh`（git ls-remote，不耗 API），变更写 `upstream-head.txt` 与 /home/nick/.gopi/ftlc-upstream-watch.log。已 enable+start（下次 19:00 CST）。
- 2h 报告里会报有无新 commit。
