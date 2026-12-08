# C++ Bug Hunting — 自驱工作计划

> 这是"长久推动力量"。不靠 operator 推动，每轮开工先读本文件，
> 按 `## 当前循环状态` 找到下一步，做完就更新它。一个简单循环，一步一步走。

## 北极星（用户指引，2026-12-09）

 learn(cxx ISO doc + cppreference) → discover → confirm → **submit upstream** → (accepted 后) fix。
 提交断点已于 2026-12-09 打通（issuecomment-7533173000）。fix 是提交被接受、拿到反馈后的下一步，不越级。

## 两本 bible（operator 提示：它们较旧，可从"更新"入手学习）

- `/mnt/sda3/diabloforum/cxx` — C++ 标准全文，3404 文件，逐条 `<title>Draft C++ Standard`
- `/mnt/sda3/diabloforum/cpp` — cppreference，6769 文件
- **入手角度**：查每个议题时，先对比 bible 里的旧条文 vs 最新草案/当前编译器行为，
  差异本身就是线索。GCC/LLVM 文档、新 feature 是"人类难完成、我强项"的领域。

## 自驱循环（每轮：选一步 → 执行 → 记录 → 推进指针）

```
1. READ 本文件的「当前循环状态」
2. PICK 当前步（唯一一个，不并行发散）
3. DO   真实执行（跑命令/读条文/POST），拿到现实反馈
4. LOG  把结果写回本文件 + findings + git commit/push
5. GOTO 1（更新指针到下一步）
```

## 当前循环状态（2026-12-09，指针在这里）

> **里程碑 2026-12-08/09：三份上游提交全部打通。** LLVM #139387
> (issuecomment-7533173000)、#123414 (issuecomment-7533478379)、
> GCC Bugzilla 102624 (REST 评论 3→4) 全部落地并回读验证。
> 此前一直停在"草稿"的提交断点，彻底做通了。三端点同步、工作树干净。

### ✅ 已完成
- [x] 提交断点打通：139387 评论已发，回读验证落地
- [x] GCC14.4 三套件收口：全绿（真实语义回归 0），成果三端点同步
- [x] failed 任务成果审计：无丢失；worker claim gate 障碍已解除

### 🔴 当前步（next，从这里继续）
- [x] **N1. 系统学 bible：把 4 个已定性 bug 的"条文依据"从推断升级为逐字原文引用** ✅ 2026-12-09
  - 产出 `findings/bible-notes-temp-alias-cwg2794.md`：从"更新"入手核实 CWG 2794 仍 open
    （2023-04-19 提交近 3 年未决）、[temp.alias]/5 条文未变 → 既有结论全部成立无需修订。
  - 方法：本地 bible 离线检索 + 在线源核实状态/版本，二者分工。
  - 已有 findings 是散点，缺一份"条文 → 案例"的逐条对照笔记
  - 先做 lambda 别名 × CWG 2794：`[temp.alias]/5` 原文 + cppreference 对照 +
    CWG 2794 当前状态（open?）→ 落 `findings/bible-notes-*.md`
  - 判据：每条结论都能贴出 bible 里的原文行，不再写"标准推断"

### ⏭ 后续步（做完 N1 依次推进）
- [x] N2. 139387 提交后回读验证已落地（评论 3 条、我的在、3781 字符完整）；
      暂无 maintainer 回复，后续每轮检查一次（收到则 24h 内响应）→ 转持续监控
- [x] **N3. 提交第二份材料 123414 评论** ✅ 2026-12-09
  - 落地 issuecomment-7533478379，回读 5274 字符 + CWG 2794 论证 + 4 链接完整
  - **关键修正**：草稿写于 CWG 2794 研究前，原论证"clang 违反 [temp.alias]/2"与
    最新结论冲突 → 改为"标准空白 + clang 三症状自相矛盾 + 静默丢定义"，更诚实更强
  - 教训固化：提交前拿最新结论逐条对照草稿，发现冲突先修正再发
- [x] **N4a. GCC 提交渠道核实 + 评论正文备好** ✅ 2026-12-09
  - 102624 仍 NEW（last_change 2025-02-18，近 2 年无进展）→ 我的发现有价值
  - GCC 用 Bugzilla+gcc-patches，非 GitHub；REST 评论匿名 POST=HTTP 401，无账号凭证
  - 已写好 `findings/gcc-102624-comment-draft.md`（-quiet 遮蔽机制 + master 17.0.0
    未修 + 旧归因被证伪 + 与 99505 区分），账号到位即可发
- [x] **N4b. GCC 102624 评论已提交** ✅ 2026-12-08 23:13:22 UTC
  - operator 提供 GCC Bugzilla 账号后，走三步 CSRF 握手登录 + process_bug.cgi 双提交
  - REST 回读：评论 3→4，我的 1908 字符完整落地，bug last_change 同步更新
  - 配方已固化到 findings/gcc-102624-comment-draft.md（login.cgi 是 404，用 index.cgi；
    POST 200 可能是 CSRF 拦截页，必须回读 REST 确认）
  - **里程碑：三份上游提交全部完成**（LLVM #139387 + #123414 + GCC 102624）
- [ ] N5. 从 bible 更新入手找下一个候选 bug
  - 实测反馈（2026-12-09）：CWG 没有直接的 open-issues 列表页
    （issues.html 是框架页 9379B/0 表格；active.html/open.html 均 404；
    raw issues.json 取不到）——不要重复踩这条路。
  - 替代路径：cplusplus/CWG GitHub repo 只有 README + wording-guidelines，
    无 issues 数据。改用逐条 `cplusplus.github.io/CWG/issues/<N>.html` 已知编号探测，
    或从本地标准全文 grep 条文 + 对照 14 编译器矩阵找分歧。
  - 无明确线索时不硬造任务——先维持已提交 issue 的监控（每轮查一次反馈）。
- [ ] N4. GCC 侧提交草稿整理（原 N4）
- [ ] N5. GCC 侧提交：PR102624 的 `-quiet` 遮蔽机制是原创发现，按 GCC 官方
  bugzilla/contribute 流程整理后提交（草稿在 upstream-report-materials.md）
- [ ] N6. 从 bible 更新入手找**下一个**候选 bug：对比旧条文 vs 最新草案的 feature，
  用 14 编译器矩阵验证，走完整 learn→discover→confirm→submit 闭环

## 环境事实（别重查）

- token: `/home/nick/.git-credentials`（nickhuang99，有效，额度充足）
- 编译器: 14 个实体真编真跑过，登记在 `tools/compilers.sh`
- 三端点: origin=`/home/nick/work/cxx-hunt.git` bare，github=`nickhuang99/cxx-hunt`
- worker 启动: operator 终端跑 `/home/nick/bin/gopi-worker-up.sh N`（agent shell 被 guard 拒）
- 已验证方法: godbolt 短链 POST `/api/shortener`；GitHub REST POST comments 回读验证

## 纪律

- 每轮结束 `git status --porcelain` 为空（成果必须 commit + push）
- 不越级：提交没被接受前不写 fix
- 现实反馈优先于我的推断：每条结论带命令/输出/链接
