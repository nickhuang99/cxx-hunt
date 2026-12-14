<!-- doc-class: normative -->
# PM 任务书 12-15 执行记录（C1~C5）

## C2 — PR 描述草稿（完成，未提交）

`findings/i139387-fix/PR-draft.md`（3059B）：根因 3 句 + 7 行 diff + 红绿证据（未补丁 "PLEASE submit a bug report" SIGSEGV / 补丁版 "error: declarator requires an identifier" rc=1）+ lit SemaCXX 3/3 PASS + 已知边界（delegate 路径未覆盖、诊断措辞与 clang17 不同）+ 提交清单（操作员批准/逐字复核/未提交）。**状态：草稿，等操作员说"发"才发。**

## C3 — delegate 路径继续挖（完成，结论：需原作者提供复现）

不满足于"未覆盖"，实际尝试 5 种触发方式，全部只报普通错误、未复现原始 SIGSEGV：
1. 构造函数模板 + decltype(lambda) 参数（c3a）
2. 类模板构造函数 + decltype(lambda)（c3b）
3. 构造函数模板实参为 decltype(lambda)（c3c）
4. 用 issue 原始编译 flag `-g -gdwarf-4 -S` 跑重构程序
5. 最小 delegate 模板重构 issue 原始程序（c3-original）

clang-16（未补丁 install 版）与 clang-17 在这些用例上均 rc=1 普通类型错误、无 "PLEASE submit"。

**结论（明确，按 PM 要求二选一）**：该路径需要 issue 原作者提供精确的 `delegate` 定义（编译器探索器预置的头文件），我们无法用本地重构可靠复现，故本补丁不覆盖该路径。这不是偷懒，是 5 次实测后的诚实边界。

## C5 — 反例搜索（完成，且推翻了我自己的结论）

PM 问：找过"官方说支持、实测也支持"和"官方说不支持、实测也不支持"的样本吗？之前没找——现在补，各一个：

| 样本 | 官方声称 | 本机实测（源码构建 4 编译器） | 一致性 |
|---|---|---|---|
| constinit 正常用法 `constinit int x=42;` | P1143R2 GCC≥10 / Clang≥10 | gcc11/16 + clang13/17 全 rc=0 | **一致-支持** ✅ |
| CTAD from inherited ctor | P2582R1 Clang 官方 "No" | clang13/17 全 rc=1 拒绝 | **一致-不支持** ✅ |
| 129335（原结论的"矛盾"） | GCC 称 P1814R0≥10 / Clang 称 19 Partial | gcc11 rc=1、gcc14/15/16 rc=0、clang13/17 rc=0 | 见下 |

**重要说明（见 C4 二次修正）**：本节我一度据跨版本现象推断"129335 是 GCC 11→14 特性演进、非 bug"——**该推断被 bug 原文推翻**。两个反例样本（一致-支持/一致-不支持）本身仍然成立、证明官方矩阵可信；但对 129335 的归类推断错了：它其实是真 ICE regression，且我 HTML 里归到 P1814R0 也是错的（详见 C4）。这个反复正好说明"没读 bug 原文就下结论"的危险，已固化到记忆。

## C4 — 第二个真 bug（进行中：129335 是真 ICE regression，已复现）

**重要二次修正（我差点再犯一次"没读 bug 原文就下结论"）**：上面 C5 我一度写"129335 是 GCC 11→14 特性演进、不是 bug"——这是错的。读了 bug 原文 + maintainer patch 后确认：

- **#129335 官方 summary**：`[14/15/16/17 Regression] ICE in tsubst_template_args with nested class template argument deduction and inherited constructors`，status=NEW。报者 richard.qin.x 2026-12-05：GCC 13.4 通过、14.1+ 在 C++23/26 ICE、trunk 仍复现。
- 我第一次测简化用例（去掉 is_same 断言 + f<int,4>() 实例化）不 ICE；用上游 patch 附的**完整 80 行测试**在 gcc16.2 与源码 build gcc15.3 cc1plus 上**都复现 ICE**（`internal compiler error: in tsubst, at cp/pt.cc`，cc1plus rc=4）。再次印证：简化常丢触发条件，必须用上游原测试。
- **我 HTML 里把 129335 归为 P1814R0（alias CTAD）也是错的**——它是 nested class template deduction + inherited constructors 的 ICE，与 P1814R0 无关。此错误需修正。

**上游已有 patch**（Richard Qin 2026-12-05，gcc-patches）：`inherited_ctad_tweaks` 增加 `outer_args` 参数并 `scope = tsubst(scope, outer_args, ...)`，修因是对 inherited ctor 的 USING_DECL scope 未代入外层模板实参致模板参数层级不匹配。patch 11KB（含邮件头），pt.cc 部分 4 hunk（+17 行有效代码）+80 行回归测试。

**C4 进展**：patch 已应用到 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/pt.cc`（patch 命令 4 hunk 全中，签名已变 4 参数 + tsubst 代入在 31294 行），红基线已锁（源码 build cc1plus rc=4 ICE），增量编译 `make -j2 cc1plus`（job-2）中。待绿验证。

原候选评估（保留作为过程记录）：116967 有 `[dcl.constinit]/1` NDR 例外、124600 maintainer 说仅 clang 接受可能本就非法——这两条确实不适合做"明确 bug"，但 129335 适合，之前低估了。

## 下一步（等 PM 裁决，不硬造）

1. 修正 HTML 02/03 里 129335 的 P1814R0 错误关联（C5 发现）——**这是我现在就该做的诚实修正**。
2. 119247 深挖（若 PM 要继续第二个 bug）。
