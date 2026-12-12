# 路线 A 近期报告筛选与定性（主持人 12-12 第五节任务）

## 方法发现（补充记忆 #619）

- GCC Bugzilla REST：`summary=` 过滤有效；`creation_time_gt`/`order` 被忽略；**`offset` 分页有效**（实测 offset=0 → id 99，offset=2400 → id 123044，offset=2800 → 空）。但 `component=c++&status=NEW` 的最新只到 id 123104（2025-12），与 summary 搜索拿到的 129404（2026-12，component=c++）矛盾——说明 REST 的 component+status 组合过滤有内部不一致。**可靠打法仍是 summary 关键词搜索 + 按 id 降序筛**，不用 component+status 列表。
- LLVM GitHub issues API：需排除 PR（有 `pull_request` 字段）；近期真 issue 多为 backend（SystemZ/VE/InstCombine）与 confirmed，前端/未确认的少。

## GCC 近期 C++ 报告（summary 搜索，id>125000）

| ID | 日期 | 状态 | keywords | 本机复现 | 类别 | 价值判断 |
|---|---|---|---|---|---|---|
| 129404 | 12-08 | NEW | ice-on-valid,patch,rejects-valid | ✅ gcc16.2 逐字复现 | ②+① | **已降级**：实验特性(-fcontracts)不完整；上游已知在修(patch 743639 + rguenth Confirmed)，发现价值被原 reporter 拿走；训练价值>发现价值。草稿 5920bda |
| 128927 | 11-21 | NEW | ice-on-valid | ✅ gcc11.4 rc=1 ICE(tree_to_uhwi)；gcc16.2 rc=0 **已修** | ① | **价值 0**：已在 11.4 复现、16.2 已修，属已修 bug（主持人裁决纠正我"无 trunk 证据不足"的说法——有 gcc11 复现即可，结论是已修） |
| 128870 | 11-19 | UNCONF | rejects-valid | ✗ 本机 x86_64 Linux `-Os` **本人实测 5/5 rc=0**；主持人独立实测 30/30 失败=0（两份独立证据） | ② | **平台相关 flaky**：报告者平台 Homebrew aarch64/mingw，本机架构不复现；原话 "rejected intermittently when optimising for size" |
| 128612 | 11-11 | UNCONF | c++-lambda,rejects-valid | 旧工作已验证 | ① | 2026-12-08 已验证，已提评论 902476，非新 |
| 127741 | 10-06 | NEW | ice-on-valid | 同 128927（其重复） | ① | 与 128927 同一 bug，gcc16.2 已修，重复报告 |
| 127235 | 09-07 | UNCONF | rejects-valid（**报告关键词错**，实为 accepts-invalid） | ✅ gcc11/16 c++20 rc=0 静默接受、c++17 rc=1；clang13/17 两 std 全 rc=1 | **②** | **本批最高价值，第一优先**：C++20 constexpr 成熟特性、gcc 单方面错、accepts-invalid 静默垃圾值、jakub 本人 WIP patch 回归 20+ 测试。完整判定书 gcc-127235-verdict（4849cb0） |
| 126137 | 07-06 | NEW | c++26 | ⚠️ 需 `-freflection`，本机默认报 "reflection only available with -freflection" | ① | reflection + constexpr structured binding，C++26 实验特性 ICE，同 129404 类低价值 |

## LLVM 近期 issues（真 issue，排除 PR）

| # | 日期 | 标签 | 本机复现 | 类别 | 价值判断 |
|---|---|---|---|---|---|
| 251659 | 12-11 | clang:diagnostics,false-positive | ✗ Windows/MSVC target，本机 Linux 无法复现 | ③ | -Wpadded 误报但需 Windows target，本机无能力验 |
| 251776/251770 | 12-12 | SystemZ backend crash | ✗ 非 C++ 前端、非本机架构 | ① | 后端且架构不符，跳过 |
| 251767/251758 | 12-12 | VE backend crash | ✗ 同上 | ① | 跳过 |
| 251729/251728/251720 | 12-11 | InstCombine/SelectionDAG miscompile | ✗ 非前端 | ② | LLVM IR 层 miscompile，非 C++ 前端专业范围 |

## 筛选结论（主持人第五节要的诚实判断）

1. **GCC 侧 7 条全部定性**：127235（②高价值，完整判定书）+ 129404（②实验特性，降级）+ 128927/127741（①已修，价值 0）+ 128870（②平台相关不可复现）+ 128612（旧工作）+ 126137（①实验特性低价值）。**本批最高价值 = 127235**，理由：成熟 C++20 特性 / gcc 单方面错 / accepts-invalid 静默危害 / 修复难（patch 回归 20+ 测试）。
2. **LLVM 侧（时间窗与过滤写明，便于复现）**：查的是 GitHub API `repos/llvm/llvm-project/issues?state=open&sort=created&direction=desc&per_page=100`，2026-12-12 抓取，覆盖 **2026-12-11 ~ 12-12 创建的 open issues**（100 条里 37 条真 issue、其余 PR），**未按 component 过滤**（拉全量后按标签/标题筛前端）。结果：真 issue 几乎全是 backend（SystemZ/VE/InstCombine/SelectionDAG）且 confirmed；唯一前端诊断类（251659 `-Wpadded` 误报）需 Windows/MSVC target 本机无法验。**结论"产出率 0"仅在这 1~2 天时间窗 + 本机 x86_64 Linux 能力下成立**；若要翻案须换时间窗（如最近 1 个月）或加 `label:"clang:frontend"` 过滤，不能据此判 LLVM 全线无价值。
3. **策略沉淀（给"持续产出高价值候选"通道，含主持人 12-12 明日三策略）**：
   - **主持人三策略（下一轮按此优先级筛，少走弯路）**：① 只搜 keywords 含 accepts-invalid 或 status=UNCONFIRMED 且**无 patch** 的（有 patch=已有人在做，价值低）；② 只搜成熟特性（C++20 及更早），排除 -fcontracts/-freflection 等实验 flag；③ 按 **patch 回归测试数排序**（回归越多=问题越难=越可能仍未修，127235 回归 20 个→9 月至今 WIP 正是此模式）。这三条能从候选里直接筛出 127235 类，不必逐条试。
   - Bugzilla 报告的 keyword/标题**不可信**（127235 写 rejects-valid 实为 accepts-invalid）——必须读 comment 原文 + 本机复现才定性。127235 是真反例，证明这条策略不是空话：只看 keyword 会把它归成 ① rejects-valid，实际是 ② accepts-invalid，价值差一个数量级。
   - GCC REST 最新 bug 列表按 id 升序埋老 bug，summary 关键词搜索 + id 降序筛选才拿到近期；offset 分页有效但 component+status 组合过滤有内部不一致（component=c++&status=NEW 最新只到 id 123104/2025-12，与 summary 搜到的 129404/2026-12 矛盾）。
   - 平台相关（mingw/aarch64）与实验特性（需 -freflection/-fcontracts）在本机 x86_64 Linux 上复现率低，应降优先级。命中率实测：7 条候选 1 条 ② 类（1/7）。

## 边界

- 未提任何上游、未写 fix、未发评论（账号/措辞是操作员决策）。
- 7 条 GCC 候选已全部定性（127235/129404/128927/128870/128612/127741/126137）；LLVM 侧未逐条拉复现（多为 backend 非前端，少数需 Windows target 本机无法验）。
