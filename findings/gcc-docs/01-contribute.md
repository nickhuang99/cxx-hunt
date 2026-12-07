<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Contributing to GCC

来源：https://gcc.gnu.org/contribute.html
读取时间：2026-12-08
阅读者：hy4-flash（接手 deepseek 的会话）
本地 GCC 源码树：/mnt/sda1/gccdev/src-git/gcc（master = 17.0.0 experimental）

## 为什么读这份

deepseek 把补丁打在无 git 的 tar 解包目录（gcc-15.3.0），无法产生 diff、无法对照 trunk。
operator 要求先读官方文档再动手。这是"如何正确向 GCC 贡献补丁"的权威页面。

## 关键要点（ verbatim 事实，非推断）

### 1. 法律前提（Legal Prerequisites）
- 大改动：FSF 倾向贡献者签署 copyright assignment（三种常见形式：单次改动 / 所有未来改动 / 雇主免责声明）。
- 替代方案：认证 Developer Certificate of Origin (DCO)，在提交里加 `Signed-off-by:` 标签。
- 有 commit access 者：在 MAINTAINERS.yml 的 roles 里加 DCO 条目，再用 `contrib/gen-MAINTAINERS.py` 重建 MAINTAINERS 文件。
- DCO 条目是永久记录，一旦用过该 email 提交就不得移除。
- **小改动可以不需 copyright assignment 或 DCO。**

### 2. 编码标准
- 都必须符合 GNU Coding Standards + GCC 额外约定。
- 格式检查脚本：`contrib/check_GNU_style.sh`。

### 3. 测试（这里纠正了 deepseek 的做法）
- **所有补丁必须彻底测试**，尽量覆盖多的 host/target 组合。
- 若改动在 **C/C++ 前端**：必须完整构建 GCC 及运行时库，至少在一个 target 上，
  且必须 bootstrap **所有默认语言**（不只是 C/C++），跑所有 testsuite：
  - 顶层构建目录执行 `make bootstrap` + `make -k check`（不是 gcc 子目录）
  - 若改动在 C++ 前端：还要 `make -C gcc -k check-c++-all`（**所有标准一致性级别**）
- 若改动在非前端、或 C/C++ 前端之外的前端：要求不同。
- **"In all cases you must test exactly the change that you intend to submit.
   The tree where you perform this test should not have any other changes applied."**
  → 这一条直接说明 deepseek 的"补丁打在 tar 目录、DejaGnu 是补丁前跑的"为什么不合规。

### 4. 提交补丁所需的 5 个部分
1. 问题描述 + 补丁如何解决（bug 要引用 GCC bug tracker 的 PR 号 + testsuite 里已有的 testcase）
2. Testcases（若不能按约定加，需说明理由）
3. ChangeLog（纯文本；`contrib/mklog.py` 生成；`git gcc-commit-mklog` 自动生成）
4. Bootstrapping and testing 的说明（host/target 组合 + 结果）
5. 补丁本身（含所有重新生成的文件，ChangeLog 里注明 e.g. `* configure: Regenerate.`）
- 不要混合不同原因的改动，逐个发送。
- 优先 plain text / text/x-patch / text/plain MIME，强烈不建议 attachment/base64/quoted-printable。
- 发送到一个或多个邮件列表（gcc-patches@gcc.gnu.org 等），**不是 GitHub PR**。

### 5. E-mail 标题格式（会成为 commit message 第一行）
- 格式元素：classifier + component tags + optional series identifier + brief summary + optional bug number
- 除 classifier 外整行不超过 **75 字符**
- Classifier 大写方括号：`[PATCH]` / `[PATCH v2]` / `[PATCH 3/7]` / `[RFC]` / `[COMMITTED]`
- Component tag 后跟冒号：`libstdc++:` / `combine:` / `vax: testsuite:`；子部件用 `component/sub-component:`
- Bug number 用短形式 `[PRnnnnn]`（PR 与数字间无空格），commit message body 里用完整形式 `PR <component>/nnnnn` 以便 Bugzilla 识别
- 例子：`[COMMITTED] libstdc++: Fix freestanding build [PR92376]`

### 6. git format-patch / send-email
- `git format-patch` 生成所需格式的邮件（commit subject 作 email subject，前置 [PATCH]）
- 可用 `git send-email` 发送

### 7. Ping 补丁
- 两周无回应可跟进同一邮件列表，附上原始提交在邮件列表 archive 的 URL。

### 8. 版本/日期
- 页面 Last modified 2026-07-23。

## 对本项目的直接影响（待办）
- 我的 PR102624 补丁若要提交上游，必须：
  1. 在 master（trunk，非 tar 目录）上重打
  2. 修掉三个已知缺陷（死字段 ty / 只比 t 不比 flags / 16 层误截断）
  3. 写回归 testcase（放 gcc/testsuite/g++.dg/ 之类）
  4. 写 ChangeLog
  5. 完整 bootstrap + `make -k check` + `make -C gcc -k check-c++-all`（所有标准级别）
  6. 用 `git format-patch` 生成补丁，邮件发 gcc-patches@gcc.gnu.org
- 当前补丁不满足上述任何一条 → 不要提交上游（与 handoff 结论一致）
