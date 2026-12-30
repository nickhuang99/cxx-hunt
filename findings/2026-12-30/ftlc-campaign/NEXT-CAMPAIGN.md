# 新 campaign 计划（2026-12-30 下午，按 PM「先写计划再动手」）

## A. 48 条首轮 DIFF 根因分组（14 批 campaign = C++11/17/23 的 22 个 batch-result.tsv，291 特性）

数据源：`tasks/cpp*-batch-*/batch-result.tsv` 里 verdict=DIFF 的 48 行（复核命令：`grep -c DIFF`）。

| 组 | 数量 | 内容 | 处置 |
|---|---|---|---|
| G1 accepts-ill-formed（语义差异） | 36 | ftlc cc=0 gcc=clang cc=1（[[fallthrough]] 位置、0x1.8 无指数、auto x{1,2}、inline 块作用域、throw(T)、size 等） | 全部已发 issue #1211–#1263；无漏提 |
| G2 rejects-valid（缺符号/缺 header/缺约束） | 4 | ftlc cc=1 gcc=clang cc=0 | 全部已发 issue（含 #1234/#1238/#1239 等） |
| G3 FTM(#701) | 1 | __cpp_* 宏值（#701 已知） | 不重提 |
| G4 static_assert-unchecked(#410/#888) | 1 | static_assert 条件未求值只 warn | 不重提 |
| G5 dup/既有 issue | 5 | #1046/#16/#1215/#1210 等 | 不重提 |
| G6 gcc≠clang（非 ftlc-only） | 1 | p0001r1 remove register | 不提交 |
| G7 无 draft 的 8 条 | — | 逐条见下表：3 条属 G1 已提、1 条 #1210、1 条 #1298、1 条 G6、2 条已提 | 无漏提 |

> 计数命令（复核用）：`awk -F'\t' '$8=="DIFF"' tasks/cpp{11,17,23}*/batch-result.tsv` 后按 note 关键词分组。
> 另有扩展 25 批（C++14/20/26）95 条 DIFF：是 #1276–#1360 的来源；除 1 条 ftlc 领先（p3309r3）、9 条归 #410/#998/#810/#1121/#1311 家族外，其余 85 条均已提 issue。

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
