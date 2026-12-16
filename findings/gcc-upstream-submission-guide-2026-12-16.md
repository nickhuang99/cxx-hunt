<!-- doc-class: normative -->
# GCC 上游提交指南（操作员 2021 日记经验 + GCC 官方文档） + 129335 patch 格式演练

> 操作员 12-16 语音指令（经 PM 转达）：读 2020/2021/2022 日记里 GCC bug fix 流程记录 + GCC 官方开发者文档，
> 作为 KPI 尝试；G1 写指南，G2 用 129335 patch 走真实流程演练（**不提交、不发邮件**），G3 列 Checklist。
> 本文所有“官方原文”均为本机 curl 下载（evidence/gcc-*.html，2026-12-16 08:5x CST 实拉）后的逐字摘录。

## G1 · 两部分来源

### A. 操作员日记（路径两机不同，同一份文件：HP = `/mnt/sda3/diabloforum/public_html/2021.htm`，sager = `/home/nick/diabloforum/2021.htm`；两份 md5 逐字一致 `8539362a106de6a9a1312cceb9c9a384` 实测。下文行号两机通用）

- 第 13206 行附近（八月六日）：`https://gcc.gnu.org/contribute.html#patches`「GCC patch requirement」——
  第一次记下 patch 要求。
- 第 13736 行附近（八月二十六日）：`contrib/mklog` 用法（`git diff HEAD > patch.diff` 输入 mklog 生成文件 list）；
  `contrib/compare_tests` 比较两次 `make check` 的 testsuite 目录。
- 第 13925 行附近（八月三十一日）：第一次提交 —— 耗费两个月，“惴惴不安”地提交到
  `gcc-patches@`（gcc.gnu.org/pipermail/gcc-patches/2021-August/578493.html）。
- 第 14619–14620 行（九月二十六日）：wiki `GettingStarted` 的 `gcc-patch` 步骤 + `codingconventions.html#ChangeLogs`。
- 第 14857–14866 行（九月三十日）：`git gcc-verify` 的来历 —— 必须从 `git://gcc.gnu.org/git/gcc.git` clone、
  跑 `contrib/gcc-git-customization.sh` 生成 alias；alias 真身是
  `contrib/gcc-changelog/git_check_commit.py`（日记里原样贴了 alias 定义）；当时遇到的错误
  `ERR: cannot find a ChangeLog location in message` 就是它给的。
- 第 14920–14983 行（十月一日）的**完整工作流**（日记原文逐条）：
  1. 一次性 `contrib/gcc-git-customization.sh` 配好（需从 git://gcc.gnu.org/git/gcc.git 克隆，关键是 `git gcc-verify`）；
  2. 改代码，`git add` 新增文件（含测试例）；
  3. `git diff HEAD > patch.diff`；
  4. `contrib/mklog.py patch.diff > commit-comment.txt` 生成模板（新版按 `#PR` 自动生成 PR 条目）；
  5. 编辑 `commit-comment.txt`：**第一行标题 <75 字符、不要加 `[PATCH]`**（`git format-patch -1` 会帮你加）、
     空一行后写说明（**75 字符换行**，老式文本编辑器不 wrap）、ChangeLog 条目在更新的文件后，
     **超过 75 字符换行开头用 tab**、**开头大写、现在时态、句号结尾**；
     例子：`gcc/cp/ChangeLog:` 空行后 `	* decl.c (grokparms): Conditional drop cv-qualifier.`
  6. `git commit -a -F commit-comment.txt`；
  7. `git gcc-verify` 验证；
  8. `git format-patch -1 rev` 生成 email 文本；
  9. `git send-email` 发信（见日记十月二日：`/home/nick/.gitconfig` 的 `[sendemail] smtpEncryption=tls smtpServer=smtp.gmail.com
     smtpUser= smtpServerPort=587`；Gmail 要开「更严格安全设置」或应用专用密码；也得装 git-email；
     日记十月二日原话「大侠们的工作流程都是直接使用 git format-patch 直接发 email」）。
- 第 14985–15002 行（十月二日/三日）：第一次成功发完整流程
  （gcc.gnu.org/pipermail/gcc-patches/2021-October/580817.html，附件 attachment.bin 就是 format-patch 输出）；
  同一天发现 `template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr){ }` 的
  `driver 无误 / cc1plus crash` 现象（与今天 PR102624 的 -quiet 遮蔽同族）。
- 第 15195–15225 行（十月八日/九日）：血泪教训 —— ①大侠早就回了邮件自己没收到；②两三个月的工作最终
  证明想法虽好但 GCC 现状不接受，只得以总结邮件收场（gcc-patches/2021-October/581208.html）；
  ③「只有在 git 下工作才是正解，所有补丁都这样子做」。

### B. GCC 官方开发者文档（本机 curl 200，逐字摘录；原文在 evidence/）

1. **contribute.html**（19,781 B）
   - Legal Prerequisites：大贡献要 FSF copyright assignment，或 DCO `Signed-off-by:`；小改动可无。
   - Coding Standards：GNU Coding Standards + GCC 自己的 conventions；不合规的提交会「returned with a request
     to address any such problems」；`contrib/check_GNU_style.sh` 辅助。
   - Testing Patches：**改 C++ 前端 → 完整 bootstrap + `make -C gcc -k check-c++-all`**（所有标准档）；
     一般原生配置 `make bootstrap && make -k check`；“you must test exactly the change that you intend to submit”；
     对照用 gcc-testresults 或改前改后两次测试。
   - Submitting Patches：邮件必须含 ①问题/补丁说明（bug 引用 GCC bug tracker）②测试例（不能加要说明理由）
     ③ChangeLog（plaintext；`git gcc-commit-mklog` 可自动生成）④bootstrap 与测试的 host/target 与结果
     ⑤patch 本体（尽量 plain text / text/x-patch；不同理由的改动**不要混在一个 patch**）。
   - Email subject 规则：`[PATCH]` / `[PATCH v2]` / `[PATCH 3/7]` / `[RFC]` / `[COMMITTED]`；
     component tag 后加冒号（如 `c++:`、`libstdc++:`、`combine:`）；bug 号短式 `[PR nnnnn]`（正文里写全 `PR c++/nnnnn`）；
     整行（不含 classifier）≤75 字符。**subject 会成为 commit message 第一行**。
   - `git format-patch` 生成 subject 自动加 `[PATCH]`；`git send-email` 发；两周无回复可 ping 同一列表
     并附原邮件存档 URL；无写权限要提醒 approver。
2. **wiki GettingStarted**（23,085 B）：「Contributing to GCC in 10 easy steps」——
   Get sources → Build → Test → Debug → Format（join gcc@ 与 gcc-patches@ 两个列表）→ Submit（format-patch + mklog →
   发 gcc-patches，CC 相关 MAINTAINERS）→ FSF copyright assignment 或 DCO → 前几个 patch 在邮件里请人代 commit →
   有经验后申请写权限。
3. **codingconventions.html**（53,206 B）的 ChangeLogs 节：ChangeLog 条目**就是 git commit message 的一部分**，
   自动进对应 ChangeLog 文件；`contrib/mklog.py` 生成模板；`git gcc-verify` 检查；
   组件：git_description / committer_timestamp（`2020-04-23  Martin Liska  <mliska@suse.cz>`，名字两边各两空格）/
   changelog_location / changelog_entries 等。
4. **gitwrite.html**（25,622 B）：写权限要现有 maintainer 的 sponsor；git clone via `git+ssh://username@gcc.gnu.org/git/gcc.git`；
   文件数多的规矩（commit message、`ChangeLog` 自动生成）。
5. **bugzilla**（12-16 之前多轮已实测）：`gcc.gnu.org/bugzilla/rest/bug/<id>` REST 可用；报 bug 需 Bugzilla 账号。

## G2 · 129335 patch 格式演练（在真 GCC 树上做，未提交上游、未发邮件）

- 环境：`/mnt/sda1/gccdev/src-git/gcc`（gcc-mirror master，HEAD=`d368af68aa3`，16.5 万文件，
  partial clone blob:none 已修好空索引，status 0 脏）。
- 步骤（与日记十月一日 workflow 一一对应）：
  1. `git checkout -b gcc-129335-rehearsal`；
  2. `git apply --index upstream-patch-pt.cc.diff`（upstream-patch 来自 129335 的 2026-12-05 官方 patch，
     apply 前 `git apply --check` rc=0，index blob 与 HEAD:gcc/cp/pt.cc = 7569e0b6e 一致）；
  3. 把测试例 `class-deduction-inherited11.C`（80 行，来自 findings/gcc-129335-fix）放到
     `gcc/testsuite/g++.dg/cpp23/class-deduction-inherited11.C` 并 `git add`；
  4. 写 `commit-comment.txt`：subject `<75`、带 `PR c++/129335` 正文、两个 ChangeLog 段
     （`gcc/cp/ChangeLog:` 列 pt.cc 两处；`gcc/testsuite/ChangeLog:` 列 New test），**逐条带 tab 缩进**；
  5. `git commit -F commit-comment.txt`（rehearsal 作者身份；commit 40f62520443）；
  6. `python3 contrib/gcc-changelog/git_check_commit.py HEAD -v -p`
     → **`Checking 40f625204435e539e5113816fa9d4a06b04d5c74: OK`，rc=0，打印出两段 ChangeLog 生成结果**；
  7. `git config alias.gcc-verify` 后 `git gcc-verify HEAD` → 同样 `OK`；
  8. `git format-patch -1 HEAD --stdout` → 176 行 patch，`Subject: [PATCH] c++: substitute outer template args in
     inherited CTAD tweaks [PR129335]`（[PATCH] 自动加，标题含前缀 79 字符，见 G3 的 <75 提醒）；
  9. `bash contrib/check_GNU_style.sh 0001-129335.patch` → rc=0，只报 1 条风格 warning
     （`71:+ processing_template_decl_sentinel ptds (/*reset*/false);` — “Sentences should end with a dot”，
     来自 upstream patch 自身代码，不是我的 message）。
- **负例红证**：另起分支做坏 commit（加文件但 message 无 ChangeLog）→ `git_check_commit.py` 输出
  `FAILED / ERR: cannot find a ChangeLog location in message`，**rc=1**。
  （空提交 --allow-empty 是 OK——检查脚本只检查改动文件；要红必须带文件没 ChangeLog。）
- 演练分支 `gcc-129335-rehearsal` 留在本地 clone（未 push、未发邮件、未动远端）；无写权限。
- 证据文件：`evidence/commit-message.txt`、`evidence/git_check_commit.out`、`evidence/check_GNU_style.out`、
  `evidence/0001-129335-rehearsal.patch`、`evidence/diff-stat.txt`。

## G3 · 若今天真要发：缺什么 + Checklist

| 项 | 现状 | 要补 |
|---|---|---|
| 测试例位置 | `g++.dg/cpp23/class-deduction-inherited11.C`（80 行，{ dg-do compile { target c++23 } }）| 已就位；注意其内部用的是手写 is_same 而非 std（避免 #include 依赖） |
| ChangeLog | git-check 通过（OK） | 无 |
| `git gcc-verify` 版本 | 现 clone 的 `contrib/gcc-changelog/git_check_commit.py` 本机 python3 + GitPython 3.1.24 能跑 | 提交前用同一 master 版本再跑一次 |
| **subject 长度** | 实测 commit subject = `c++: substitute outer template args in inherited CTAD tweaks [PR129335]` = **71 字符 ≤75** ✓（contribute.html 原文：整行**不含 classifier** 不超过 75；`[PATCH] ` 前缀 8 字符不在内 → format-patch 整行 79 但合规）。若想更短可用 55 字符版 `c++: substitute outer args in inherited CTAD [PR129335]` | 合规，无需改 |
| commit message 里的 full PR 形式 | `PR c++/129335` 在正文 ✓ | 无 |
| Signed-off-by | 演练 message 没带；CI 格式**不强制** | 操作员 DCO 需要 `Signed-off-by: 姓名 <邮箱>`（或 FSF assignment） |
| send-email 配置 | 本机没有 `[sendemail]`；日记给的 Gmail 配方需 Gmail 应用专用密码 | 配 `/home/nick/.gitconfig` sendemail.*；装 git-email；或直接贴 patch 文本发出 |
| 收件人 | 按 MAINTAINERS.yml：c++ component maintainer = Jason Merrill `<jason@redhat.com>`、Nathan Sidwell `<nathan@acm.org>`（本机用 python 解析 MAINTAINERS.yml，roles 里 Maintainer: c++）；列表 `gcc-patches@gcc.gnu.org` | To/Cc：`gcc-patches@`；CC maintainers；也可以 CC 报告者/作者 Richard Qin（原 patch 作者） |
| 版本约定 | 用 `[PATCH v2]`（如果上一版已发过；这是首版则 `[PATCH]`）；series 用 `[PATCH n/M]` | 按实际 |
| bootstrap + check-c++-all 实测 | 本机有 15.3.0 打补丁后的 DejaGnu `dg.exp=cpp23/*` 4766 PASS/0 FAIL（只一子集）；**没有完整 `make bootstrap + make check-c++-all`** | contribute.html 要求「完整 bootstrap + 所有标准档 check-c++-all」，缺这条，邮件里不能声称已 bootstrap 完整通过；须先补跑或如实写「仅 cpp23 子集」 |
| 版权/法律 | 未做 | DCO `Signed-off-by:` 或 FSF assignment |
| 发信 | **未发（按指令）** | 操作员点头后：`git send-email --to=gcc-patches@gcc.gnu.org --cc=jason@redhat.com --cc=nathan@acm.org 0001-*.patch` |

### 一句话结论
GCC 的格式关（ChangeLog、ChangeLog 位置、tab/时态、subject、`git gcc-verify`）在本机**已真跑通**；
真正还没满足的硬要求是 **完整 bootstrap + check-c++-all 的测试声明** 与 **DCO/FSF**，
（subject 实测 71 ≤75 合规，无需改短）。所以“今天要发”还差两件：完整 bootstrap + check-c++-all 实测、Signed-off-by。
