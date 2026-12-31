# WORKER BRIEF · FTLC 12-31 批 · 库未测成员页实测（wave-2 · 段 4/8：lib-137..lib-148）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md` 与 `PLAN.md` §19-§21。

本段包含 12 个 batch、共 240 个 cppreference **库成员页**（来源 matrix/untested-96-batches.tsv，按 C++26→23→20→17→14→11 排序；每 batch 20 页，清单在 `tasks/<batch_id>/pages.tsv`）。
**标准版本以 tasks/<batch_id>/pages.tsv 的 std 列为准**（`-std=c++26/-std=c++23/-std=c++20/-std=c++17/-std=c++14/-std=c++11 -O0`，三方一律）。

## 待测 batch 清单
| batch_id | 页数 | 页面清单文件 |
|---|---|---|
| lib-137 | 20 | tasks/lib-137/pages.tsv |
| lib-138 | 20 | tasks/lib-138/pages.tsv |
| lib-139 | 20 | tasks/lib-139/pages.tsv |
| lib-140 | 20 | tasks/lib-140/pages.tsv |
| lib-141 | 20 | tasks/lib-141/pages.tsv |
| lib-142 | 20 | tasks/lib-142/pages.tsv |
| lib-143 | 20 | tasks/lib-143/pages.tsv |
| lib-144 | 20 | tasks/lib-144/pages.tsv |
| lib-145 | 20 | tasks/lib-145/pages.tsv |
| lib-146 | 20 | tasks/lib-146/pages.tsv |
| lib-147 | 20 | tasks/lib-147/pages.tsv |
| lib-148 | 20 | tasks/lib-148/pages.tsv |

## 每个 batch 的固定做法（继承 12-30 与 wave-1 约定）
1. 从本地 cppreference 镜像读页面（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/PAGE.html`），读懂语义与 since 版本。
2. 每成员一个最小但穿透性用例（典型用法 + 边界/反例），用 FTLC 内嵌库实测（std 头不来自 libstdc++）。
3. 三方实测：ftlc `/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux`（FTLC_NOCACHE=1）、gcc 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64，-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu）、clang 23.1.8 `/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++`（同 gcc16 头 -isystem，-L/mnt/sda1/gccdev/install/lib64 -lstdc++）。
4. 判定四态：`支持` / `拒绝` / `ftlc-unsupported` / `DIFF`。DIFF 必须有 repro_min.cpp、gcc/clang 期望、ftlc 实际首行、ISO 条文或 cppreference 路径、GitHub 查重（`https://api.github.com/search/issues?q=repo:rysana-os/ftlc ...`）结果（写 dedup-search.txt）。已知家族不重提（#701 FTM 宏、#1044/#1142 约束、#1365/#1371/#1373 版本门、#1413-1416、#1522、#1593-1599、#1962 等）——命中就在 note 写 known #N。
5. 落盘（每 batch）：`tasks/<batch_id>/<slug>/` 下 case.cpp、cmd.txt、result.txt、verdict.md（DIFF 加 repro_min.cpp、dedup-search.txt、issue-draft.md）；批次汇总 `tasks/<batch_id>/batch-result.tsv`（列：feature_id<TAB>feature<TAB>paper<TAB>gcc_cc<TAB>clang_cc<TAB>ftlc_cc<TAB>run_same<TAB>verdict<TAB>note），行数 = 20。
6. 完成后 git 提交（cxx-hunt，逐文件 git add，`git status --porcelain` 干净）并把 batch-result.tsv 绝对路径写进 deliverable。worker 不自行提 issue（HP 复核后提）。

## 资源（本地，勿访问官网 cppreference）
- cppreference 镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 工具：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tools/`（run3.sh、create_issue.py、ftlc-diff.sh）
- 沙盒：`export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX)`；禁写源码树与共享目录；单 worker 用完删沙盒

## 验收口径（HP 验收）
- 每 batch batch-result.tsv 行数 = 20，无遗漏；每条有 case.cpp + result.txt；
- DIFF 有 repro_min + 查重 + verdict.md；新 candidate 有 issue-draft.md；
- 不编数字；没跑完写 not_run + 原因；
- 提交后在 deliverable 写 batch-result.tsv 绝对路径与 commit sha。
