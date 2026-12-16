# 2026-12-17 — C 线当日交付

（生成于 2026-12-16 06:55；本文件在当天结果全部齐后更新）

## 目录

| 文件 | 内容 |
|---|---|
| `01-lambda-matrix-156cells.md` | 12 用例 × 13 编译器 = 156 格（pristine 23.1.7），差异 0/156 |
| `02-accepts-invalid-scan-98cells.md` | 反向扫描 14 特征 × 7 编译器 = 98 格；**GCC 侧候选 0**（P3424R2 12-16 晚已证伪，Bugzilla 125833 FIXED 17.1）+ clang22/23 codegen 断言崩溃 |
| `03-gcc16.2-dejagnu-subdirs.md` | GCC 16.2 bootstrap 非 cpp23 子目录：concepts + template 全 0 FAIL |
| `04-upstream-drafts-review.md` | 两份上游草稿复核（129335 comment / i139387 PR），仍 DRAFT NOT SUBMITTED |
| `05-iso-draft-and-cppreference-update.md` | **ISO 草案 2026-12-02（eel.is）+ cppreference v20250209 更新（12-16 KPI 第 1/2 条；3523 section / +422-56 / 6756 文件 / 10 锚点 local==live）** |
| `06-github-draft-source-and-refresh-plan.md` | **缺口回答：cplusplus/draft 只出 LaTeX 不出 HTML（245MiB）、12-02 后 42 commit 要不要补、sda3 不建议 clone、刷新机制一行** |
| `evidence/` | 7 件：矩阵 tsv 3 份 + 两个 .sum + 两份草稿 + 2 份实测记录（见下） |

## 摘要（数字）

1. **156 格矩阵（第 1 条）**：12 用例 × 13 编译器（4 GCC + 9 clang，pristine 23.1.7）
   - 差异格 **0 / 156**；与 12-07 旧矩阵 7 用例逐格 0 差异；新 5 例 08~12 全 rc=0
   - `evidence/matrix-pristine23.tsv`（726B，13 行 × 14 列）
2. **反向扫描 98 格（第 2 条）**：14 个 clang 官方 No 特征 × 7 编译器
   - clang 侧「官方 No 而接受」候选 **0**
   - GCC 侧「官方称未支持却接受」候选 **0**（原 P3424R2 候选已证伪：Bugzilla 125833 RESOLVED FIXED（Jakub 2026-07-17 实现于 17.1）；gcc17 `-std=c++29` rc=1 正确报错，c++23/c++26 下旧版接受属正常）
   - 额外强候选：**clang 22/23 的 constexpr structured binding codegen 断言崩溃**
     （`CGExpr.cpp:3715/3509 "Should not use decl without marking it used!"`，-c rc=134/1；
      -fsyntax-only rc=0；P2686R5 partial=PR#160337，上游 issue #214006 open）
   - `evidence/accepts-invalid-matrix-pedantic.tsv` + `...-default.tsv`（各 493B）
   - `evidence/p2686-codegen-crash-evidence.txt`
3. **GCC 16.2 bootstrap DejaGnu 子目录（第 3 条）**：
   - g++.dg/concepts 1215 PASS / 32 UNSUPPORTED / **0 FAIL**（`evidence/gcc16.2-concepts-gpp.sum` 95365B）
   - g++.dg/template 9823 PASS / 23 XFAIL / 2 UNSUPPORTED / **0 FAIL**（`evidence/gcc16.2-template-gpp.sum` 745729B）
   - 连同 12-15 的 cpp23（245 文件 4766 PASS / 0 FAIL）→ 三子目录 0 FAIL
4. **草稿复核（第 4 条）**：两份草稿事实复核通过（md5 不变），
   129335 4766/113/16/0 与 15.3 bootstrap 实测一致；i139387 崩溃区间 13/14/16 实测复现、
   pristine 23.1.7 rc=1 不崩（结论不受 pristine 影响）。仍 DRAFT NOT SUBMITTED，未提交上游。
   `evidence/gcc-129335-comment-draft.md` 1783B / `evidence/i139387-PR-draft.md` 3059B
5. **godbolt + compilers.sh pristine 口径（第 5 条）**：
   - compilers.sh 23.1.7 注释标 pristine；godbolt 23.1.7 label 加 pristine，
     `systemctl --user restart godbolt-local.service` 后 13/13 POST /run rc=0
   - `evidence/godbolt-13-of-13-pristine.txt`
   - PROJECT.md 未改（表里 23.1.7 已指向同一路径，15 条清单完好）
6. **12-17 目录落盘（第 6 条）**：本目录

## evidence 清单

- accepts-invalid-matrix-default.tsv (493B)
- accepts-invalid-matrix-pedantic.tsv (493B)
- gcc-129335-comment-draft.md (1783B)
- gcc16.2-concepts-gpp.sum (95365B)
- gcc16.2-template-gpp.sum (745729B)
- godbolt-13-of-13-pristine.txt
- i139387-PR-draft.md (3059B)
- matrix-pristine23.tsv (726B)
- p2686-codegen-crash-evidence.txt
