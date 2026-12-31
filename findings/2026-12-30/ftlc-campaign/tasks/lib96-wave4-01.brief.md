# WORKER BRIEF · FTLC 12-31 批 · 库成员页 wave-4 补跑（段 1/3：lib-157..lib-164）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md` 与 `PLAN.md` §19-§21。

本段补跑 5 个 batch：这些 batch 在 wave-2/3 已有 `batch-result.tsv`，但其中的 **not_run** 行（会话预算内没跑完）和 **cc=99（SPAWN-ERROR）/ cc=124（TIMEOUT）** 行不算判定，必须重跑。

**做法**：只重跑缺口行，保留其余已判定行不动。
1. 打开 `tasks/lib-NNN/batch-result.tsv`，挑出 `verdict==not_run` 或 `gcc_cc/clang_cc/ftlc_cc` 任一为 `99`/`124` 的行。
2. 对每行：确认 `tasks/lib-NNN/<slug 目录>/case.cpp` 存在且语义正确，用标准版本（pages.tsv 第 1 列 C++11/14/17/20/23/26 → `-std=c++NN -O0`）三方实测：ftlc 0.5.9 x64-linux official（FTLC_NOCACHE=1）/ gcc 16.2.0 / clang 22.1.8（用 gcc16 头）或 clang 23.1.7。
3. 编译超时 60-120s；若出现 cc=124 必须重试到非 124；确实跑不完写 not_run + 原因，**不得编造**。cc=99 是命令未执行（spawn 失败），修命令重跑。
4. 回写 batch-result.tsv 对应行（9 列不变：fid feature paper gcc_cc clang_cc ftlc_cc run_same verdict note），并更新该 slug 的 result.txt / verdict.md。

## 待补 batch 清单 (batch_id | 缺口行数)
- lib-157: 11 行缺口
- lib-158: 13 行缺口
- lib-162: 14 行缺口
- lib-163: 19 行缺口
- lib-164: 20 行缺口

## 验收口径（HP 验收）
- 缺口行全部有真判定（非 not_run / 非 99 / 非 124），batch-result.tsv 行数仍 = 20；
- 改动过的 slug 有 case.cpp + result.txt；DIFF 写 verdict.md（含三方行为与查重结果）；
- git add 单目录提交（不要 `-A`），每完成 1-2 个 batch 就 commit 一次（会话预算 60min 会 kill）；`git status --porcelain` 干净。
