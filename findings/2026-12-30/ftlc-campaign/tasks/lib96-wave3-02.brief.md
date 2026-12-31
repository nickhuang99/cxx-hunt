# WORKER BRIEF · FTLC 12-31 批 · 库未测成员页实测（wave-3 · 段 2/3：lib-115..lib-131）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md` 与 `PLAN.md` §19-§21。

本段包含 12 个 batch、共 240 个 cppreference **库成员页**（清单在 `tasks/<batch_id>/pages.tsv`）。
**标准版本以 pages.tsv 的 std 列为准**（`-std=c++26/-std=c++23/-std=c++20/-std=c++17/-std=c++14/-std=c++11 -O0`，三方一律）。
注意：机器负载可能高，编译超时用 60-120s，若出现 cc=124 (TIMEOUT) 必须重跑该用例（不得把 124 当判定）；确实跑不完写 `not_run` + 原因，不要编。

## 待测 batch 清单
| batch_id | 页数 | 页面清单文件 |
|---|---|---|
| lib-115 | 20 | tasks/lib-115/pages.tsv |
| lib-116 | 20 | tasks/lib-116/pages.tsv |
| lib-117 | 20 | tasks/lib-117/pages.tsv |
| lib-118 | 20 | tasks/lib-118/pages.tsv |
| lib-120 | 20 | tasks/lib-120/pages.tsv |
| lib-121 | 20 | tasks/lib-121/pages.tsv |
| lib-122 | 20 | tasks/lib-122/pages.tsv |
| lib-123 | 20 | tasks/lib-123/pages.tsv |
| lib-124 | 20 | tasks/lib-124/pages.tsv |
| lib-129 | 20 | tasks/lib-129/pages.tsv |
| lib-130 | 20 | tasks/lib-130/pages.tsv |
| lib-131 | 20 | tasks/lib-131/pages.tsv |

## 每个 batch 的固定做法（继承 wave-1/2 约定）
1. 从本地 cppreference 镜像读页面（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/PAGE.html`），读懂语义与 since 版本。
2. 每成员一个最小但穿透性用例（典型用法 + 边界/反例），用 FTLC 内嵌库实测。
3. 三方实测：ftlc `/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux`（FTLC_NOCACHE=1）、gcc 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64，-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu）、clang 23.1.8 `/mnt/sda2/clangdev/install/clang-22.1.8/bin/clang++`（-nostdinc++ 同 gcc16 头 -isystem，-L/mnt/sda1/gccdev/install/lib64 -lstdc++）。
4. 判定四态：`支持` / `拒绝` / `ftlc-unsupported` / `DIFF`。DIFF 必须有小复现 + 查重（GitHub search API）+ dedup-search.txt + issue-draft.md。已知家族不重提（命中在 note 写 known #N）。
5. 落盘：`tasks/lib-<NNN>/<slug>/` case.cpp、cmd.txt、result.txt、verdict.md（DIFF 另加 repro_min.cpp、dedup-search.txt、issue-draft.md）；汇总 `tasks/lib-<NNN>/batch-result.tsv`（9 列：fid feature paper gcc_cc clang_cc ftlc_cc run_same verdict note），行数=20。
6. 每完成 2-3 个 batch 就 `git add` 单文件提交一次（防止会话预算耗尽丢失），`git status --porcelain` 干净后把 batch-result.tsv 绝对路径写进 deliverable；**不要一次攒到最后才提交**。

## 资源（本地，勿访问官网 cppreference）
- cppreference 镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 工具：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tools/`（run3.sh、create_issue.py、ftlc-diff.sh）
- 沙盒：`export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX)`；禁写源码树与共享目录；单 worker 用完删沙盒

## 验收口径（HP 验收）
- 每 batch batch-result.tsv 行数 = 20，无遗漏；每条有 case.cpp + result.txt；
- 无 cc=124 残留；DIFF 有 repro_min + 查重 + verdict.md；
- 不编数字；没跑完写 not_run + 原因。
