<!-- doc-class: normative -->
# 核实报告 · DeepSeek 接手，独立复核 sager study/2026-12-14 全天交付

日期：2026-12-14（晚）
核实人：接手的新会话（操作员指"前任脑子糊涂"，要求细致核实今天在 sager 提交的工作）
方法：不采信前任自报，凡关键结论都当场现测/现 curl / 现跑；发现过期或错误就改，并把改动落三端。

## 一、核实结论一句话

前任的**核心实测是真的**（ICE 复现、两个补丁红绿、4 条上游评论存在、tsv 内部自洽），但交付里留了 **4 处过期/错误**，我已全部改正：
1. `REGRESSION-SCOPE.md` 在 **HP** 的 study 副本是旧版（含"源码不完整/.exp 缺失"错误诊断）→ 已从 cxx-hunt 新版同步（sager/S3 已是新版，仅 HP 本机漏)。
2. `01-evidence-record.md` 的 **129335 段是旧描述**（写"版本分歧/P1814R0"，没说 ICE regression）→ 已补更正框。
3. `01` 里数字过期且自相矛盾：**RESOLVED 10 vs 11**（tsv 实测 11）→ 改 11；**"9 对象/24051B"、"HTML 12049"** → 实测 **31 文件 / 201832B / 02 HTML 12701B**。
4. `04-upstream-interactions.md` 写 **"4 条评论暂无 maintainer 新回复"** → 已过时：**LLVM #123414 有 maintainer zygoloid 2026-12-09 02:05:35Z 的回复**（comment 7537772454，1453 字符），且**逐条反驳了我们评论的第三条论点**（"clang 三症状自相矛盾"）。已诚实记录为"我方论点被驳回"。

## 二、逐项独立核实（都是我自己跑/curl 的，不是抄前任）

### A. 机器与仓库
- 本机 `hostname` = **nick-HP**（操作员消息里的 `nick@nick-sager:~/diabloforum/study/2026-12-14$` 是 **sager** 那台的提示符；两台都有 `/home/nick/diabloforum/study/2026-12-14`，之前看错容易混）。ssh sager 通。
- cxx-hunt：接手时 HEAD `76f4d3b`，工作树干净。`HANDOFF.md` 存在。

### B. 129335 红绿——我亲自重测
- 未修 gcc 15.3（install）编译报者例子 vqKhr13Mx → `internal compiler error: in tsubst, at cp/pt.cc:16714`。
- 精确 rc（纯重定向，不经管道）：**gcc 11.4.0 rc=1 ice=0；gcc 14.4.0/15.3.0/16.2.0 都 rc=1 ice=1**（与官方 `[14/15/16/17 Regression]` 一致）；修好 cc1plus（build 15.3）rc=0 ice=0 err=0。
- 操作员第一个例子 sM7njsvK4：4 个 gcc 全 rc=0 ice=0（本就不崩）。
- verify-129335.sh 我亲手跑：红 ICE / 绿 rc=0 / link rc=0 / run rc=0，全部复现。

### C. i139387 红绿——我亲自重测
- 未补丁 clang-16（install）repro-a.cpp：**rc=1 + "PLEASE submit a bug report"(SIGSEGV)**。
- 补丁版 clang-16（build，Dec14 17:43）：rc=1 + `error: declarator requires an identifier`（正常诊断，无崩溃）。
- 两个对照 control-*.cpp：未补/补丁都 rc=0。
- 前任的 lit 回归我扩了范围：复跑它声称的 3/3 PASS 成立 → 再跑 **整个 SemaCXX 目录：1043 tests / 1039 Passed / 1 XFAIL / 3 Unsupported / 0 Failed**（6.51s）。无回归。
- 一个小坑：用 `| head` 会把崩溃的退出码变成 rc=74（SIGPIPE），直接重定向才是 rc=1——不是文档错。

### D. 4 条上游评论——我现 curl 逐条核实存在
- GCC 102624 comment **902035**（nickhuang99@hotmail.com，2026-12-08T23:13:22Z，1908 字符）✓
- GCC 128612 comment **902044**（2026-12-09T01:40:10Z，creator nickhuang99@hotmail.com）✓
- LLVM 139387 issuecomment **7533173000**（nickhuang99，2026-12-08T22:23:52Z，3781 字符）✓
- LLVM 123414 issuecomment **7533478379**（nickhuang99，2026-12-08T22:37:00Z，5274 字符）✓

### E. 4 条候选实测矩阵——我重跑复现（c++20 -pedantic-errors -fsyntax-only）
```
116967: gcc11=0 gcc16=0 clang13=1 clang17=1   （与 examples.tsv 一致）
124600: gcc11=1 gcc16=1 clang13=0 clang17=0
119247: gcc11=0 gcc16=0 clang13=1 clang17=1
129335: gcc11=1 gcc16=0 clang13=0 clang17=0   （简化版用例，不 ICE）
```

### F. 数据文件自洽——我复算
- bugzilla-status.tsv 31 行（含表头）、3 列；candidates.tsv 31 行、4 列；examples.tsv 17 行、5 列；两表 30 个 id 对齐差 0。
- 现 curl 抽 7 个 id 的 status 与 tsv 全部一致（129404/129335/128870/128323/116967/124600/119247）。
- status 分布实测：NEW 8 / UNCONFIRMED 8 / ASSIGNED 3 / **RESOLVED 11**（文档旧写 10，已改）。

### G. 交付覆盖
- study/2026-12-14 共 **31 文件 / 201832 B**（HP = sager = S3 对象数 31 总字节 201832）。
- S3 抽查 7 个关键对象全 HTTP 200。

### H. 状态变化（我现 curl，发现 04 已过时）
- GCC 102624 status NEW，last_change 仍 2026-12-08（我们评论时间）→ 无新回复。
- GCC 128612 status UNCONFIRMED，last_change 2026-12-09 → 无新回复。
- LLVM 139387 open，3 条评论最后一条是我们 → 无新回复。
- **LLVM 123414 有第 4 条评论 = maintainer zygoloid 2026-12-09 02:05:35Z**，逐条反驳我们第三条论点。详见 04 的更正。

## 三、我做的修改（已 commit 23bf240，三端同步）

| 文件 | 改动 |
|---|---|
| study/2026-12-14/01-evidence-record.md | 129335 段补"ICE regression"更正框(注明简化用例不 ICE/真触发形态/patch)；RESOLVED 10→11；对象数 9/24051→31/201832、HTML 12049→12701 |
| study/2026-12-14/04-upstream-interactions.md | "暂无 maintainer 新回复" → 记 zygoloid 回复并诚实写"我方第三点被驳回" |
| study/2026-12-14/gcc-129335-fix/REGRESSION-SCOPE.md (HP) | 从 cxx-hunt 新版同步（纠正错误诊断） |
| cxx-hunt findings/evidence-record-2026-12-14/{01,04} | 同上同步 |

## 四、仍需跟进（诚实边界）

1. **zygoloid 的反驳要不要回应**：他说"三点不自相矛盾、[temp.alias]/5 证明每次 LN<1> 是唯一新类型"。若再评论须先承认这一点，不得重复被驳回主张；是否回应需操作员决定（用其账号）。
2. 完整 DejaGnu 全家桶仍未在 129335 的 build 跑出汇总（前任未解决，我未动）——替代证据是 cpp23 245 测试两版对比（245/245 一致）。
3. 两个补丁仍未提交 upstream（等操作员授权）。
