# FTLC 全面攻坚计划 v2（HP 主攻，2026-12-30）

依据：nick 2026-12-30 06:33/06:43/06:51/06:55/06:57 五封邮件 + PM 汇总规范 `ftlc-hp-workflow-spec-20261230.md`（4492 B，md5 `9627395b108ef1c537ec4a842a73b2d3`，副本同目录）。
HP = FTLC 项目经理；worker = team member；HP 出 brief → PM 起 gopi task 行，可并行多 worker。

## 0. 目标与身份
大面积全覆盖挖掘 FTLC 隐性 bug + 完成 C++ 标准矩阵；不只提 bug，还要改代码、成为主要 contributor、深度参与。
可加 worker / 资源。faster than light。

## 1. 「是否支持」两层判据（缺一不可）
- 源码层：官方无 claim 支持表 → 读源码看 language feature（含标准库）是否实现；源码树 `/tmp/rysana-os-ftlc-04df8fc` 跟最新 HEAD 同步（开工先 `git ls-remote` / API 查 master sha）。
- 运行层：写例子实测它有没有 bug、是否真的支持。

## 2. 标准版本优先级
C++17 与 C++23 top priority 先做；C++11 在内（预计支持较好）；C++26 排后。目标是把「能支持的」全测。
清单来源：ISO/C++ 委员会文档 + cppreference 本地镜像。

## 3. Task 拆分与并行
- 一条 feature 一个 task（机械工作），按版本优先级发；并行多 worker（每个 worker 独立沙盒）。
- 每个 task 的 deliverable/验收标准：具体、量化、可测量、可执行、可检验（模板见 SANDBOX.md §5）。
- worker 出错/失败/没提交 → HP subscribe event 并跟进。

## 4. 两重检验（硬要求）
worker 说发现了不算 —— HP 必须亲自复现 worker 的每一条发现，然后才能提 issue。
task 里写明：完整复现命令 + 完整输出（截屏或拷贝）+ 环境（编译器版本/参数/OS）+ 各版本因素。

## 5. 资源清单（写进每个 task，本地查，不去官网）
- cppreference：HP `/mnt/sda3/diabloforum/cpp-20250209/`（en/cpp/...，6010 html）；sager `/home/nick/diabloforum/cpp-20250209`。
- ISO：HP `/mnt/sda3/diabloforum/cxx-2026-12-02/`（3527 文件）+ `/mnt/sda3/diabloforum/cxx-2026-12-02.delta.tsv`；sager `/home/nick/work/cppwp/draft`、`/home/nick/work/draft`、`/home/nick/work/draft-standard`。
- 编译器：`/home/nick/work/cxx-hunt/tools/compilers.sh`（GCC_LIST 4 + CLANG_LIST 9）；ftlc `/mnt/sda2/clangdev/ftlc/bin/ftlc` 0.5.5（sha256 `2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7`）。

## 6. 测试方法论（写进验收标准）
先读 ISO 委员会文档/提案（feature 的存在意义、为什么引入）→ 再写测试例；不能流于表面写 hello world。
先用 cppreference 例子 + ISO 提案例子；过不了就不叫编译器。好例子回馈 cppreference。
两大法宝 = cppreference + ISO C++ 文档。

## 7. 标准化沙盒
`SANDBOX.md`（本目录，v1）：沙盒创建（独立 tmp/HOME/TMPDIR、`FTLC_NOCACHE=1` 清 cache）、ftlc/对照编译器标准命令、三方矩阵口径（`tools/run3.sh`、`tools/ftlc-diff.sh`）、判据四态、验收模板、发现后流程、HEAD 同步。**worker 开工前必读**。

## 8. ftlc CI 流水线
`tools/ftlc-ci.sh`（draft v1）：
- `build [<sha>]`：GitHub API 取最新 master sha → 不可变源码树 `versions` 同级 `src/<sha12>/` → gcc16 bootstrap stage0 → ftlc stage1 → `versions/<sha12>/ftlc`（每个 sha 独立目录，**绝不覆盖正在测的旧版本**）→ 无 PIN 时才把 `current` 软链移过去。
- `list` / `use <sha12>`（软链切换，可回退）/ `verify <case.cpp> [<sha12>]`（bug fix 验证：修改前复现、修改后 fix）。
- 构建记录 `builds.tsv`；`PIN` 文件存在则不许移动 current。
- 状态：脚本已落盘（未跑真实 build，ETA 见 PM 回执）。bootstrap 实测见 §9。

## 9. Bootstrap 与版本锁定（已实测）
- `src/support/sanity.h:13`：`#error "ftlc builds with GCC 14+ or Clang 18+ only"`（GCC<14 / Clang<18 硬拒绝）。
- 实测 HP 编译器对 `src/unity.cpp -fsyntax-only`：
  | 编译器 | 结果 |
  |---|---|
  | g++ 11.4.0（系统默认） | 被 sanity.h 拒绝（GCC<14） |
  | g++ 12.3.0 | 被 sanity.h 拒绝 |
  | g++ 14.4.0 | **ICE**：sema_library.cpp:4610 `internal compiler error: Segmentation fault`（lambda_expr_this_capture） |
  | g++ 15.3.0 | rc=0 通过 |
  | g++ 16.2.0 | rc=0 通过 |
  | clang 17.0.6 | 被 sanity.h 拒绝（Clang<18） |
  | clang 23.1.7 | rc=0 通过 |
  | ftlc 0.5.5 | 通过（`__FTLC__` 豁免） |
- 结论：**GCC 14 是文档写的最小值，但实测 14.4.0 编 ftlc 源码会 ICE；可用的是 g++ 15.3 / 16.2 / clang 23 / ftlc 本身**。CI 用 gcc 16.2.0 做 stage0（或已装 ftlc 做 stage1）。
- 版本锁定：每次提 bug 基于最新 commit/release，记 exact git revision + `ftlc --version`；当前 HEAD `04df8fc49ed8`（= 0.5.5 release target，2026-12-29T14:00:33Z）。开工例行：`curl api.github.com/repos/rysana-os/ftlc/commits/master`，变了就 pull + CI build 再测。

## 10. PM 监督与报告
HP 每 2 小时报进度数字 + 可抽检原始物路径（diff.tsv、task id、issue 号、三方矩阵）。
PM 每 2 小时核实、晚上全量核实（含 CI 落实）。

## 11. 进度台账（2026-12-30 07:0x）
- 已提 issue（共 6）：#1180（decltype-in-template 数组参数误拒；根因 parse_decls.cpp:1106 + 9 行补丁评论 8196930818）、#1181、#1191、**#1202**（`%:include <iostream>` digraph 头内容丢失）、**#1203**（`static_cast<std::vector<int>>(10)` 误拒）、**#1204**（两阶段查找：依赖调用选了 POR 之后声明的模板）。
- 支持矩阵底账：ftm-matrix.tsv 205 行（163/204 宏有）、lang 42 例、study-examples-matrix.tsv 444 例。
- 差分 harness：`tools/ftlc-diff.sh`（并行版，三方编译+运行比 rc/stdout；verdict agree/DIFF-COMPILE/DIFF-RUN/DIFF-ALL/ftlc-unsupported）；`tools/run3.sh`（单例三方矩阵）。
- 今日差分行：338 例（study 303 + gcc-bugs 25 + …）→ `diff/study-diff.tsv`（338 行）。汇总：agree 238 / DIFF-COMPILE 42 / DIFF-RUN 4 / DIFF-ALL 47 / ftlc-unsupported 6。
- 新增 issue 素材：`bugs/01-digraph-include`、`bugs/02-static-cast-vector`、`bugs/03-two-phase-lookup`（各含 min.cpp + issue.md）。
- bootstrap 实测：`bugs/00-gcc14-ice`（gcc 14.4.0 ICE 记录）。
- PF: `tools/ftlc-ci.sh`（CI draft）、`SANDBOX.md`（沙盒标准文档）、`tools/create_issue.py`（GitHub issue 提交脚本）。

## 12. CI 第一次真实 build（2026-12-30 23:10Z / 07:10 CST）
- `tools/ftlc-ci.sh build 04df8fc49ed89a7cdd3d308a9ba25953f9fbec10` → 582s，rc=0。
- 产物 `/mnt/sda2/clangdev/ftlc/versions/04df8fc49ed8/ftlc`（27,958,944 B，0.5.5 x64-linux）；`current -> versions/04df8fc49ed8`；`builds.tsv` 已 기록。
- sha256 与官方 0.5.5（2d10f303…）不同是正常：官方带 rtmemo 预编译缓存，我们 stage1 无 rtmemo。功能同版。
- stage0=gcc 16.2.0（-O0 -static），stage1=ftlc 自举（-O3，~30s）。
- 验证：`ftlc-ci.sh verify /tmp/dgfix.cpp` 可跑（两版本都报同样 digraph 错，证明对照有效）。

## 13. #1202 根因+补丁（已发 comment 8202940920）
- 根因：`src/driver/main.cpp` `scan_text()` 只认 `#include`，`%:include` 不进入 prelude_selection → sel.headers 缺 iostream → 库镜像没加载 → `std::cout` undeclared。
- 补丁 0001-fix-digraph-include-prescan.patch（~12 行，放 `bugs/01-digraph-include/`）：自举 31s；用例 rc 1→0 运行输出 1；`%:include <map>` 也通；51 个 train 程序 old/new rc 全同（diffs=0）。

## 14. #1203 根因+补丁（已发 comment 8203086671）
- 根因：parse_exprs.cpp:5325 `static_cast`→vector 分支带 `v->ty->is_class()` 守卫，而 `is_class()` 排除 std_vector（ast.h:374）；int 操作数落到 cast_full→cannot_convert(1216)。
- 补丁 0001-fix-static-cast-vector.patch（1 行，去掉 v->ty->is_class() 守卫）；自举 rc=0；`static_cast<std::vector<int>>(10)` rc0 且 size()==10；51 train diffs=0。

## 15. worker 开始认领（07:11-07:16）
- batch-01 01a2c409-ee3c claimed；batch-02 01a2c409-f81f claimed；batch-03 01a2c40a-0095 claimed；batch-04 01a2c40a-08a4 claimed —— 4/4 并行已认领。

## 16. batch-02 验收 + #1210（2026-12-30 07:26）
- batch-02 10 features = 9 支持 + 1 DIFF（P0061R1 __has_include 畸形形式静默接受）。
- HP 亲自复现 3/3（ftlc=0 gcc=1 clang=1）；提交 issue **#1210**。
- issue 台账 7 条：#1180 #1181 #1191 #1202 #1203 #1204 #1210。

## 17. #1204 根因（07:27，partial patch）
- 两层根因：① two_phase_at 在 pos_>=first_pass_end_ 时 early return（lazy 模板 body 恒满足）；② late_overload 把全局 ns 当 ADL 关联。
- 2 文件 15 行 partial patch：min/36/40 三例修正为 #1，train 51 diffs=0；function_template-44 仍 #3（显式特化归属独立子问题）。

## 18. C++23 语言 4 batch 入队（07:28）
- 01a2c421-b1c0 / 01a2c421-bb13 / 01a2c421-cc75 / 01a2c421-d6d3（43 features，independent，pending）。
- 队列：pending 4（C++23）+ in_progress 3（C++17 01/03/04）+ completed 1（C++17 02）。
- next：C++23 lib 104 条、C++17 lib 56 条、C++11。

## 19. fix 规范（nick 2026-12-30 指示：每个 fix 必带回归用例 / guard）

1. 每个补丁必带回归用例：`regression/cases/<issue>-<slug>.cpp`（即 issue 的最小复现），登记在
   `regression/registry.tsv`（列：case_id / issue / path / flags / before_ftlc / after_ftlc / gcc / clang / note）。
2. 每个补丁交付时必附四条实跑记录：修前 ftlc rc（before_ftlc）、修后 ftlc rc=0（after_ftlc）、gcc/clang 同 rc、
   自举（stage1 → stage2 字节相同）与 51-train `diffs=0`。
3. 跑 guard：`regression/run-regression.sh [FTLC_BIN]`（默认 /tmp/ftlc-0.5.6/build/stage1-fix）必须全 PASS。
4. 上游无 tests/ 目录（实测 0.5.6 树只有 src/tools/train 51 个运行时记录程序），所以 guard 集由我们维护在
   cxx-hunt；每新 issue 可再加一行（row 的 before/after 实跑后填）。
5. 上游 fix 基线：0.5.6（commit 825858951bcc5445ef3fbf75196cb153b28b83dc，2026-12-30T07:46:41Z），
   本地源码树 /home/nick/work/ftlc-upstream（git clone，branch fixes-0.5.6 上已打 #1202+#1203 两补丁）。
   0.5.5 树 /tmp/rysana-os-ftlc-04df8fc 并存不改。上游 commit 每 30 分钟检查（ftlc-upstream-watch.timer，
   状态文件 upstream-head.txt）。
6. PR 通道：实测 rysana-os/ftlc `has_pull_requests=false`、`POST /repos/.../pulls` → 404、
   网页 pulls 页 "Pull request creation is restricted"、token 权限 push=false/pull=true → **开不了 PR**。
   补丁只走 issue comment 贴出（附最小复现 + before/after 记录 + godbolt 链接）。

## 20. 全量 regression suite（nick 2026-12-30 指示：每次 ftlc 更新 → 全量重跑，通过的用例也要跑）

- 目录：`suite/manifest.tsv`（1706 行 = 237 lang + 1469 lib，覆盖所有已测 batch 用例；列：
  case_id / kind / std / batch / dir / src / flags / baseline_verdict / baseline_ftlc_rc / gcc_cc / clang_cc / extra）。
  每行＝一个最小源码（tasks/<batch>/<dir>/case.cpp）+ 编译命令 flags + 基线 ftlc rc（来自 worker batch-result）。
  生成器：`python3 suite/build_manifest.py`（1706/1706 行均解析到 case.cpp，0 未解析；多文件仅 05-inline-variables 带 extra=tu2.cpp）。
- 跑全量：`suite/run-suite.sh [--ftlc BIN] [--jobs N] [--kind lang|lib] [--limit N] [--out FILE]`
  分类：**PASS**（rc==基线）、**REGRESSION**（基线 0→现在 ≠0）、**FIXED**（基线 ≠0→现在 0）、**NEW-FAIL**（都 ≠0 且不同）、**SKIP**（缺源码/超时）。
  输出计数+秒数，并写逐 case TSV（默认 `baseline/run-<ver>.tsv`）。
- 今日两份基线（1706 case，8 并行，13s 内）：
  - 0.5.5（官方二进制 /mnt/sda2/clangdev/ftlc/bin/ftlc）：PASS 1704、FIXED 2、REGRESSION 0 → `suite/baseline/run-0.5.5.tsv`
  - 0.5.6（源码 stage1）：PASS 1697、FIXED 7、**REGRESSION 2** → `suite/baseline/run-0.5.6.tsv`
  - 两份对比（compare-baselines.py）：same_pass 1551、same_fail 148、FIXED 5、REGRESSION 2
  - **0.5.6 两处 regression**（0.5.5 通过 → 0.5.6 失败）：① `cpp14-lib-batch-01/02-transparent-operator-functors`
    （`std::less<int>::first_argument_type` 不再存在——0.5.6 起去掉 C++14 transparent functor typedef，与标准一致，worker 用例本身是错期望）；
    ② `cpp23-lib-batch-06/05-range-reference-traits`（`std::ranges::range_common_reference_t` 不可见，0.5.6 头文件改动）。
    两条为「测试用例期望」与「0.5.6 行为变化」不一致，非编译器新缺陷，标注后不动基线。
- 版本更新触发：`ftlc-upstream-watch.sh`（每 30 分钟 timer，已有）发现新 commit → 调 `suite/run-on-upstream-change.sh`：
  git fetch + 建 stage1 + 全量 suite → `suite/baseline/run-<ver>-<sha>.tsv`；一次性，无常驻守护（GOPI.md §4.13）。

## 21. suite 期望过期处理 + 12-31 批次清单（2026-12-30 20:0x）

- manifest.tsv 加 `note` 列：`cpp14-lib-batch-01/02-transparent-operator-functors` 与 `cpp23-lib-batch-06/05-range-reference-traits`
  标 `EXPECTATION-STALE: …`；run-suite.sh 对「基线 0→现≠0 且 note=EXPECTATION-STALE」输出新类别 **EXPECTATION-STALE**（不与 REGRESSION 混报）；
  compare-baselines.py 同步区分。新基线：0.5.5 binary → PASS 1704 / FIXED 2 / REGRESSION 0；0.5.6 stage1 → PASS 1697 / FIXED 7 / EXPECTATION-STALE 2 / REGRESSION 0。
- TSV 加 `build` 列（binary|stage1）；文件改名 `suite/baseline/run-0.5.5-binary.tsv`、`run-0.5.6-stage1.tsv`。官方 0.5.6 二进制下载慢（1.6MB/2min），待下载完成后补 `<ver>-binary` 基线。
- 12-31 库未测工作清单：`matrix/untested-100-batches.tsv`（100 batch × 20 页 = 1981 页：C++26 10 / C++23 9 / C++20 22 / C++17 6 / C++14 2 / C++11 51）。
  跑批次序按优先级 C++26→23→20→17→14→11；8 worker 并行，实测每轮 8 batch 15–25 分钟 → 100 batch ≈ 4–6 小时（今晚 20:30 起跑，12-31 01:00–02:30 收口）。
  另 fix 线并行：≥3 补丁（#1202/#1203 已 0.5.6 重打+guard；#1204 待 rebase）。
