# 2026-12-16 — C 线当日交付

（生成于 2026-12-15 20:48；后续数字会更新）

## 目录

| 文件 | 内容 |
|---|---|
| `01-clang23-pristine-check-clang-0fail.md` | 纯净 23.1.7 重编 + check-clang = 0 FAIL（24946/19106/0） |
| `02-gcc-bootstrap-16.2-14.4.md` | GCC 16.2 bootstrap install 成功 + g++ cpp23 套件 0 FAIL；14.4 bootstrap 进行中 |
| `03-gcc15-16-feature-probe.md` | GCC 15/16 声称支持 18 特征实测 18/18 rc=0 → 0 候选 |
| `04-gcc-129335-comment-draft.md` | 129335 上游 Bugzilla 评论草稿（DRAFT, NOT SUBMITTED） |
| `05-iso-draft-and-cppreference-update.md` | **ISO C++ 草案更新到 2026-12-02（3524 页, +422/-56 条款）+ cppreference 更新到 v20250209（6756 文件）+ 10 条 eel.is 锚点实核** |
| `06-gcc-upstream-submission-guide.md` | **GCC 上游提交指南（操作员 2021 日记 + 官方 4 页）+ 129335 patch 格式演练（git gcc-verify OK）** |
| `07-operator-gcc-submit-checklist.md` | **操作员回去后照着做的 GCC patch 发送 6 步清单（谁做/账号/命令原文/现状实测）** |
| `09-129335-reply-options-for-operator.md` | **PR129335 回帖两个选项（Bugzilla comment / gcc-patches reply-all）+ 一句短帖正文，DRAFT 等操作员点头** |
| `08-gcc153-129335-check-cxx-all-result.md` | **GCC 15.3.0+129335 patch bootstrap + check-c++-all 最终数字（482961 PASS / 1 FAIL guality / 2 UNRESOLVED pr36648 / 16210 UNSUPPORTED）** |
| `evidence/` | 原始日志/sum/diff + ISO 文档更新证据（delta tsv、anchor check、local-vs-live sha、镜像脚本、GCC 官方 4 页原文、演练 patch/commit-message） |

## 摘要

1. **纯净 clang 23.1.7 = 0 FAIL**（本地研究补丁 revert 后重编）
   - 本地补丁实为 3 个 hunk：TransformedLambdas DenseMap 缓存、TemplateArgsHashValue 无条件 emplace、
     4 处 `[PROBE]` errs 输出（diff 存档 `evidence/sema-template-instantiate-local-patch.diff`）
   - 重编 274 目标 1700s；`bin/clang-23` = 167052808 B
   - 原 42 条 FAIL 重跑 **42/42 PASS (100%)**（`evidence/clang23-pristine-rerun42.log`）
   - 全量：**Total 24946 / Passed 19106 / XFAIL 27 / Unsupported 5813 / Failed 0**，803.98s
     （`evidence/clang23-pristine-full.log`；grep -c '^FAIL:' = 0；算术 19106+27+5813=24946 ✓）
   - 12-15 含补丁那轮对照：19064→19106（+42），42 Failed→0 → **与 22.1.8 口径同形**
2. **GCC 16.2 bootstrap**：stage_final=stage3、Comparing stages 2 and 3 → Comparison successful；
   `make install` 成功后 `g++ --version` = 16.2.0，`return 42` → rc=42，C++20 `<vector>` → rc=3；
   g++ cpp23 套件 **4943 PASS / 113 XFAIL / 19 UNSUPPORTED / 0 FAIL**（`evidence/gcc16.2-bootstrap-gpp-cpp23.sum`）
3. **GCC 14.4 bootstrap 完成**（22:52）：stage3 + Comparing stages 2 and 3 → Comparison successful，
   install 成功，`g++ --version` = 14.4.0，`return 42` → rc=42，C++20 `<vector>` → rc=3；
   g++ cpp23 套件 **4101 PASS / 107 XFAIL / 146 UNSUPPORTED / 0 FAIL**（evidence/gcc14.4-bootstrap-gpp-cpp23.sum）
   **GCC 15.3 bootstrap 完成**（12-16 01:22，Result=success，stage3 + Comparing stages 2 and 3 → Comparison successful）：
   install 成功，g++ --version = 15.3.0，return 42 → rc=42，C++20 `<vector>` → rc=3；
   g++ cpp23 套件 **4766 PASS / 113 XFAIL / 16 UNSUPPORTED / 0 FAIL**（evidence/gcc15.3-bootstrap-gpp-cpp23.sum）
   → **三版本 bootstrap 全过：16.2 / 14.4 / 15.3 三套 g++ cpp23 全 0 FAIL**
4. **gcc 15/16 特征探测**：515 矩阵中 gcc≥15 有 134 行，挑 18 个可编译验证 → 18/18 rc=0 → **0 候选**
5. **129335 评论草稿** 44 行/1783 B，DRAFT NOT SUBMITTED（等操作员授权）

6. **ISO 草案更新（KPI 第 1 条）**：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（旧树改名 `cxx-2024-01-12` 保留）；
   Generated on 2026-12-02、3524 html（+3 资产=3527 文件）、182,305,884 B、条款 diff **+422/-56**；
   本地 vs 现拉：随机 20 页 + 10 条结论条款页 + index 全部 sha256 相等（31 节）。
7. **cppreference 更新（KPI 第 2 条）**：`/mnt/sda3/diabloforum/cpp-20250209/`（旧树改名 `cpp-2024-07-07`）；
   v20250209 官方 tar.xz 解包 6756 文件、355,410,140 B、Cached 20250205011502；三页新旧对照见 05 号文。
   边界：v20251201 tag 无 release 资产（404），官方可下载最新仍是 20250209。
8. **GCC 上游提交指南 + 129335 格式演练（操作员 12-16 语音 KPI G1/G2/G3）**：见 06 号文；
   `git gcc-verify` 实跑 **OK rc=0**，坏提交负例 **FAILED rc=1**；未发邮件、未提交上游；缺的两件 =
   完整 bootstrap+check-c++-all 实测、DCO/FSF Signed-off-by。
9. **上游提交监控（KPI 第 5 条）**：4 条已提交逐条现查（LLVM #139387/#123414、GCC #102624/#128612）无新回复（见下）。
