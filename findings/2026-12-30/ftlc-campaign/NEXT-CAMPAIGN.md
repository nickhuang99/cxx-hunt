# 新 campaign 计划（2026-12-30 下午，按 PM「先写计划再动手」）

## A. 48 条首轮 DIFF 根因分组（14 批 campaign = C++11/17/23 的 22 个 batch-result.tsv，291 特性）

数据源：`tasks/cpp*-batch-*/batch-result.tsv` 里 verdict=DIFF 的 48 行（复核命令：`grep -c DIFF`）。

| 组 | 数量 | 内容 | 处置 |
|---|---|---|---|
| G1 accepts-ill-formed（语义差异） | 20 | ftlc cc=0 gcc=clang cc=1（如 [[fallthrough]] 位置、0x1.8 无指数、constexpr 赋值、auto x{1,2}、inline 块作用域、throw(T) 等） | 多数已发 issue #1211–#1263；逐条核对是否已提，未提的按新 issue 提 |
| G2 rejects-valid（缺符号/缺 header/缺约束） | 10 | ftlc cc=1 gcc=clang cc=0（如 <stacktrace> stub #1239、GC 库 #1238、is_aggregate #1234 等） | 同样的 issue 已发；本组逐条核 |
| G3 FTM(#701) | 3 | __cpp_* 宏值/缺失（#701 已知） | 不重提，只在 issue 挂 comment 或忽略 |
| G4 static_assert-unchecked(#410/#888) | 2 | static_assert 条件未求值只 warn | 归 #410/#888，不重提 |
| G5 dup/既有 issue | 4 | #1046/#16/#1215/#1210 等 | 不重提 |
| G6 gcc≠clang（非 ftlc-only） | 1 | p0001r1 remove register（clang error, gcc warn, ftlc 静默） | 不提交，只在 HP 记录 |
| G7 未归档/无 draft | 8 | 见下表 | 逐条判定是否值得单独新 issue（可能与已提重合） |

> 注：另有扩展 25 批（C++14/20/26）的 95 条 DIFF：已提 issue #1276–#1360 的源头，除 1 条 ftlc 领先（p3309r3）、若干归 #410/#998/#810/#1121/#1311 家族外，其余均已提。复盘无「已判值得但未提」的漏项。

### G7 待逐条判定（8 条）
| batch | feature | 现象（note 摘） | 判定 |
|---|---|---|---|
| cpp17-lang-batch-01 | p0001r1 remove register | gcc/clang 分歧非 ftlc-only → G6 | 不提交 |
| cpp17-lang-batch-02 | P0061R1 __has_include malformed | 已提 #1210（既有 issue，HP 复现确认） | 不重提 |
| cpp20-lang-batch-02 | P0634R3 missing typename | 已提 #1276 | 已提 |
| cpp20-lang-batch-02 | P0969R0 private structured binding | 已提 #1277 | 已提 |
| cpp20-lang-batch-02 | P0892R2 explicit(bool) non-const | 已提 #1278 | 已提 |
| cpp20-lib-batch-02 | P0528R3 atomic padding | 已提 #1298 | 已提 |
| cpp26-lang-batch-01 | 8 条全部已提 #1313–#1320 | — | 已提 |
| cpp26-lib-batch-04 | p3309r3 constexpr atomic | ftlc 领先实现（gcc/clang 未实现） | 不提交 |

结论：G7 无「漏提」；48 条首轮 DIFF 全部有归属。

## B. 扩面到尚未扫的 header/特性（按 版本优先级 C++17 → C++23 → C++11 → C++26）

已扫覆盖面（复核命令：`python3` 对比 matrix/*-raw.tsv 与 batch-result.tsv）：
- 12 个 matrix raw 表 593 行，batch-result 已覆盖 587 行（差 6 行 = 6 个 `C++xx feature` 假表头），**覆盖面无缺口**。
- 因此扩面不再同表，而是换维度：**cppreference compiler_support 没列但标准有的特性**（如 LWG issue 级修复、DR）与 **header 级系统性扫描**：
  - C++17 优先：`<filesystem>` API 面、`<optional>/<variant>/<any>/<string_view>` 细项、LWG 修 list
  - C++23 其次：`<expected>`、`<flat_map>`、`<mdspan>`、`<stacktrace>`、`<format>` 细项
  - C++11：`<thread>/<atomic>/<ratio>`、库 trait
  - C++26 最后：已做 4+4 批，余 cpp26 lib 细项
- 批次规模：每批 15-20 特性，预计 8 批（C++17 3 + C++23 3 + C++11 1 + C++26 1），每批 1 worker 30-50 分钟 → 并行 4 worker 约 2 小时。
- 做法复用：现有 tools/run3.sh + tools/ftlc-diff.sh + BRIEF-template.md，直接生成 tasks/<name>/ + brief 文件，提交 independent task（或先等 PM 批准范围）。

## C. 85 条已提 issue 的维护
- 15 分钟 ETag 轮询（ftlc-maintainer-poll.timer，active）已在跑；maintainer 回复 0 条（截至 2026-12-30 05:49Z）。
- 守则：不缠斗；回复时用 GitHub API + 网页回读；API 限流时走 searchbot curl HTML。

## ETA
- A（48 条根因分组核对，无漏提）已完成 — 本文档。
- B（扩面 8 批）：计划提交后 ~2 小时（4 worker 并行）。
- C（维护）：持续，每 15 分钟自动轮询。
