# 路线 A 近期报告筛选与定性（主持人 12-12 第五节任务）

## 方法发现（补充记忆 #619）

- GCC Bugzilla REST：`summary=` 过滤有效；`creation_time_gt`/`order` 被忽略；**`offset` 分页有效**（实测 offset=0 → id 99，offset=2400 → id 123044，offset=2800 → 空）。但 `component=c++&status=NEW` 的最新只到 id 123104（2025-12），与 summary 搜索拿到的 129404（2026-12，component=c++）矛盾——说明 REST 的 component+status 组合过滤有内部不一致。**可靠打法仍是 summary 关键词搜索 + 按 id 降序筛**，不用 component+status 列表。
- LLVM GitHub issues API：需排除 PR（有 `pull_request` 字段）；近期真 issue 多为 backend（SystemZ/VE/InstCombine）与 confirmed，前端/未确认的少。

## GCC 近期 C++ 报告（summary 搜索，id>125000）

| ID | 日期 | 状态 | keywords | 本机复现 | 类别 | 价值判断 |
|---|---|---|---|---|---|---|
| 129404 | 12-08 | NEW | ice-on-valid,patch,rejects-valid | ✅ gcc16.2 逐字复现 | ②+① | 实验特性(-fcontracts)不完整；上游已知在修(patch 743639 + rguenth Confirmed)；**训练价值>发现价值**，已写草稿 5920bda |
| 128927 | 11-21 | NEW | ice-on-valid | ⚠️ gcc16.2 rc=0 已修；gcc11 ICE；trunk 未本机验 | ① | 合法代码 ICE，但本机稳定版已修、只剩 trunk(checking) 可复现；本机证据不足 |
| 128870 | 11-19 | UNCONF | rejects-valid | 未跑 | ②? | immediate function 地址，需跑才知 |
| 128612 | 11-11 | UNCONF | c++-lambda,rejects-valid | 旧工作已验证 | ① | 2026-12-08 已验证(accepted by clang, rejected by gcc)，已提评论 902476，非新 |
| 127741 | 10-06 | NEW | ice-on-valid | 未跑(128927 重复) | ① | 与 128927 同一 bug（new char[(long)&a]，commit d373724d），重复报告 |
| 127235 | 09-07 | UNCONF | rejects-valid | 未跑 | ②? | C++20 uninitialized member，需跑 |
| 126137 | 07-06 | NEW | c++26 | 未跑 | ①? | reflection ICE structured binding，C++26 实验特性 |

## LLVM 近期 issues（真 issue，排除 PR）

| # | 日期 | 标签 | 本机复现 | 类别 | 价值判断 |
|---|---|---|---|---|---|
| 251659 | 12-11 | clang:diagnostics,false-positive | ✗ Windows/MSVC target，本机 Linux 无法复现 | ③ | -Wpadded 误报但需 Windows target，本机无能力验 |
| 251776/251770 | 12-12 | SystemZ backend crash | ✗ 非 C++ 前端、非本机架构 | ① | 后端且架构不符，跳过 |
| 251767/251758 | 12-12 | VE backend crash | ✗ 同上 | ① | 跳过 |
| 251729/251728/251720 | 12-11 | InstCombine/SelectionDAG miscompile | ✗ 非前端 | ② | LLVM IR 层 miscompile，非 C++ 前端专业范围 |

## 筛选结论（主持人第五节要的诚实判断）

1. **GCC 侧**：近期 C++ 报告以 ①ice-on-valid / rejects-valid 为主；唯一本机可复现的 129404 已被上游 confirm+patch（发现价值被原 reporter 拿走）。UNCONFIRMED 的 128870/127235 值得试复现（②类候选），但按"不为凑数硬做"原则，须主持人确认是否继续。
2. **LLVM 侧**：近期真 issue 几乎全是 backend（非 C++ 前端）且 confirmed；唯一前端诊断类（251659）需 Windows target 本机无法验。**LLVM 这条线在当前本机能力下产出率≈0**。
3. **策略建议（供主持人裁决）**：若目标是"持续产出 ②③ 类高价值候选"，GCC 的 UNCONFIRMED + 无 patch 筛选（128870/127235）比 LLVM 更有希望；若这些也 confirm/不可复现，则判据需再扩展（如 ③诊断质量类的系统性扫描，而非依赖上游报告）。

## 边界

- 未提任何上游、未写 fix、未发评论（账号/措辞是操作员决策）。
- 128870/127235/126137 未跑（未确认是否继续，避免凑数）。
