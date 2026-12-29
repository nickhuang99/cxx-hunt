# FTLC 任务清单（HP 出 brief → PM 起 gopi task 行，可并行多 worker）

## 已就绪
| 批次 | 文件 | feature 数 | 版本 | 状态 |
|---|---|---|---|---|
| cpp17-lang-batch-01 | tasks/cpp17-lang-batch-01.tsv | 10 | C++17 语言 | 待发 |
| cpp17-lang-batch-02 | tasks/cpp17-lang-batch-02.tsv | 10 | C++17 语言 | 待发 |
| cpp17-lang-batch-03 | tasks/cpp17-lang-batch-03.tsv | 10 | C++17 语言 | 待发 |
| cpp17-lang-batch-04 | tasks/cpp17-lang-batch-04.tsv | 9  | C++17 语言 | 待发 |

清单来源：本地 cppreference `compiler_support/17.html`（`matrix/cpp17-lang-raw.tsv`，40 行，去掉表头一行为 39 个 C++17 语言特性）。
库特性：`matrix/cpp17-lib-raw.tsv`（56 行）待拆批次。
C++23：`matrix/cpp23-lang-raw.tsv`（43 行）+ `cpp23-lib-raw.tsv`（104 行）待拆批次（top priority，排在 C++17 批次后或并行）。
C++11 / C++26 排后。

## 每个 task 的通用 brief
`tasks/BRIEF-template.md`（必读）+ `SANDBOX.md`（沙盒/命令/判据/验收模板），task 正文粘贴本批次 feature 列表（tasks/cpp17-lang-batch-NN.tsv 内容）。
交付路径约定：`/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp17-lang-batch-NN/<feature-id>/`，批次汇总 `tasks/cpp17-lang-batch-NN/batch-result.tsv`。

## 提交建议（给 PM）
4 个 task 可独立并行（`parent_task_id=independent`），repo=/home/nick/work/cxx-hunt，tags=[ftlc, matrix]。
每个 task brief 全文 = BRIEF-template.md + `## 待测 feature（本批次）` + batch TSV 内容（HP 已备好，见 tasks/cpp17-lang-batch-NN.tsv）。

## 第二批（C++23 语言，43 features，4 batch 已于 07:28 入队）
| 批次 | 文件 | feature 数 | 状态 |
|---|---|---|---|
| cpp23-lang-batch-01 | tasks/cpp23-lang-batch-01.tsv | 11 | 已入队 pending 01a2c421-b1c0 |
| cpp23-lang-batch-02 | tasks/cpp23-lang-batch-02.tsv | 11 | 已入队 pending 01a2c421-bb13 |
| cpp23-lang-batch-03 | tasks/cpp23-lang-batch-03.tsv | 11 | 已入队 pending 01a2c421-cc75 |
| cpp23-lang-batch-04 | tasks/cpp23-lang-batch-04.tsv | 10 | 已入队 pending 01a2c421-d6d3 |
C++23 lib（104 行）待下一批拆。
