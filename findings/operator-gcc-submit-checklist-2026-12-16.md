<!-- doc-class: normative -->
# 操作员回去后照着做：GCC 129335 patch 发送 6 步清单

> 操作员 12-16 裁决：现在**不发**邮件；先把「发邮件到底需要用户做什么」写清。
> 本清单按操作员给的 6 步写，每步标明 **谁做（操作员 / agent C）**、需要的账号、命令原文、
> 本机（nick-HP）当前实测状态。状态是 2026-12-16 09:xx CST 实测（`/home/nick/.gitconfig`/`dpkg -l git-email`/`ls /usr/lib/git-core/git-send-email`）。
> 相关：06 号文（指南 + 演练）、`evidence/`（演练输出）。

## 0. 现状一览（本机实测）

| 项 | 实测 | 谁做 |
|---|---|---|
| git-email 包 | **已装**：`dpkg -l git-email` = `ii 1:2.34.1-1ubuntu1.17 all`，`/usr/lib/git-core/git-send-email` 存在；git 2.34.1 | 无需 |
| `/home/nick/.gitconfig` `[sendemail]` | **已有**：`smtpEncryption=tls` `smtpServer=smtp.gmail.com` `smtpUser=nickhuang99@gmail.com` `smtpServerPort=587`（`[user]` email=nickhuang99@gmail.com / name=qingzhe huang） | 操作员 |
| `sendemail.smtpPass` / 应用专用密码 | **未设**（`git config --get sendemail.smtpPass` exit=1） | 操作员 |
| 邮箱账号 | 本 agent 没有邮箱；`[user]` 用的是 nickhuang99@gmail.com、操作员说可先试 Hotmail | 操作员 |
| signed-off-by | 演练 commit 未带 | 操作员（名义） |
| bootstrap + check-c++-all | **已起跑**（12-16 11:45，unit gopi-gcc153-checkcxxall，干净 15.3.0+129335 patch，见第 3 步） | agent C 无人值守 |

## 第 0 步（操作员）：选邮箱 + 配发信（sendemail）+ 应用专用密码

- **谁做**：操作员。需要的账号：你的邮箱（Gmail 或 Hotmail）。
- 本机已有 Gmail 的 smtp 配置（见上表），缺的是**密码**：Gmail 的普通密码会被拒，要
  「应用专用密码」（Google 账号 → 安全 → 两步验证开启后 → 应用专用密码，16 位）。
  操作员日记 2021.htm 十月二日原文也给的是这条（`smtp.gmail.com` 587 + 「gmail 需要默认的更严格的安全设置」）。
- 若用 Hotmail/Outlook：`[sendemail]` 改为 `smtpServer = smtp.office365.com`，`smtpUser = <你的 hotmail>`，`smtpServerPort = 587`，
  `smtpEncryption = tls`。
- 命令原文（操作员自己执行，密码不贴进任何仓库/文档）：
  ```bash
  # 已有 Gmail 配置只需补密码（git 会把 smtpPass 存在 /home/nick/.gitconfig，提醒：该文件勿提交）
  git config --global sendemail.smtpPass '<应用专用密码>'
  # 或用 Hotmail 时：
  git config --global sendemail.smtpServer smtp.office365.com
  git config --global sendemail.smtpUser  '<你的邮箱>'
  git config --global sendemail.smtpServerPort 587
  git config --global sendemail.smtpEncryption tls
  git config --global sendemail.smtpPass    '<应用专用密码>'
  ```

## 第 1 步（操作员，或我代跑命令但密码由操作员先把上面配好）：git send-email 自测（发给自己）

- **谁做**：操作员配好密码后，命令可让我 C 代跑（不需要再问你）；也可操作员自己跑。
- 目的：确认格式/smtp 通，不碰上游。用演练产出的 patch 文本（`evidence/0001-129335-rehearsal.patch`：
  `Subject: [PATCH] c++: substitute outer template args in inherited CTAD tweaks [PR129335]`，176 行）发到自己的地址：
  ```bash
  # 在 gcc clone 里或直接对 patch 文件（不用仓库）：
  git send-email --to='<你的邮箱>' --from='<你的邮箱>' \
      /home/nick/diabloforum/study/2026-12-16/evidence/0001-129335-rehearsal.patch
  ```
- 收件箱里应看到主题带 `[PATCH]`、正文含 `diff --git a/gcc/cp/pt.cc ...` 与两段 ChangeLog。
- 注意：演练 patch 的签名是 `agent C (cxx-hunt rehearsal) <rehearsal@localhost>` —— 自测只验格式可；正式发前要换成你的
  `From:` / `Signed-off-by:`（见第 2 步，需要在你自己的 clone 里重做 commit 或 `git format-patch --from`）。

## 第 2 步（操作员）：DCO `Signed-off-by:` 或 FSF copyright assignment

- **谁做**：操作员（要你的名义和邮箱；我不能代签）。
- 官方口径（contribute.html Legal Prerequisites，12-16 curl 原文）：
  - 大贡献要 FSF copyright assignment（填表，发送 assign@gnu.org 一份）；或
  - 以 DCO 认证：在提交里加 `Signed-off-by: Your Name <your@email>` 一行（`git commit -s` 自动加）。
    「Contributors with commit access」也可在 MAINTAINERS.yml 里登记 DCO，但你现在无写权限，用邮件签 DCO 即可。
  - 小改动可无 copyright assignment 或 DCO 认证。
  - 129335 是 Richard Qin 写的 patch、你是验证并报送？**注意归属**：129335 的 patch 作者是 Richard Qin
    （gcc-patches 2026-12-05），本机演练只是格式验证；若你要发**你自己的**新补丁必须用你的名义签 DCO。
    若只是补评论（Bugzilla 已提交过），发邮件时不要冒用作者签名。
- 命令示例（操作员名义）：
  ```bash
  git -c user.name='qingzhe huang' -c user.email='<你的邮箱>' commit -s -F /tmp/commit-comment.txt
  # 或在已有 commit 上重写加签名：
  git commit --amend --signoff --reset-author   # 注意会改 author，慎用
  ```

## 第 3 步（可由我 C 无人值守先跑，不用等你）：`make bootstrap` + `make check-c++-all` 实测

- **谁做**：可无人值守 → agent C 可自己跑（操作员 12-16 新授权：执行类工作别攒着）。
- 现状：15.3.0 已 bootstrap 过（`/mnt/sda1/gccdev/gccs-build/15.3.0-bootstrap/`，stage_final=stage3，
  cc1plus 388,445,448 B，12-16 01:13）；但该源树同时含两个本地补丁
  （`gcc/cp/error.cc` 的 `aggr_printing_guard` 4 处 + `gcc/cp/pt.cc` 的 129335 `inherited_ctad_tweaks` outer_args），
  不是 contribute.html 要求的「only intended change」。且只跑过 g++.dg/cpp23 子集（4766 PASS/0 FAIL）。
- `check-c++-all` 真身（`gcc/cp/Make-lang.in:282` 原文）：
  ```make
  check-c++-all:
  	$(MAKE) RUNTESTFLAGS="$(RUNTESTFLAGS) --stds=98,11,14,17,20,23,impcx" check-g++
  ```
  → 档位：`--stds=98,11,14,17,20,23,impcx` 全跑 `check-g++`。
- 要做的话（干净口径）：用 `src-git/gcc`（master，已含 129335 官方 patch 的 apply 演练）或 15.3.0 去掉本地补丁，
  全新 build 目录做 `make bootstrap`（`--enable-languages=c,c++,lto`，约 1 小时量级，参考 15.3 bootstrap job 时长）
  然后 `cd gcc && make check-c++-all`（DejaGnu，墙钟参考：15.3 已跑过三套件合计约 6.3 小时；check-c++-all 是全 7 档，可能更久）。
  磁盘：/mnt/sda1 剩 114G、/mnt/sda2 剩 267G。
- **已起跑（12-16 11:45 CST，无人值守）**：systemd-run --user 单元 `gopi-gcc153-checkcxxall`（MainPID 2924841，
  WorkingDirectory `/mnt/sda1/gccdev/gccs-build/15.3.0-checkcxxall`，脚本 run.sh 存档）。
  源码 = **干净 15.3.0 tarball** 解包 `/mnt/sda1/gccdev/gccs/gcc-15.3.0-clean/` + **只打 129335 官方 patch**
  （pt.cc 4 hunk 全中；测试例 class-deduction-inherited11.C），**不含** error.cc 的 aggr_printing_guard 本地补丁
  → 满足 contribute.html「test exactly the change you intend to submit」口径。
  步骤：configure（同 15.3.0-bootstrap 的 flags，前缀改 gccs-install/15.3.0-checkcxxall）→ make -j4（bootstrap）
  → make -C gcc check-c++-all（`--stds=98,11,14,17,20,23,impcx` 全档）。产物：build.log / check-cxx-all.log / DONE。
  守候：job-18 在单元退出时打印结果（不轮询派任务）。

## 第 4 步（操作员点头后，发）：把 `[PATCH]` 发给 gcc-patches

- **谁做**：操作员点头后才发（操作员裁决：「先不发 GCC」）。命令可由我执行或操作员执行。
- 收件人（MAINTAINERS.yml 实测解析）：
  - To: `gcc-patches@gcc.gnu.org`
  - CC: `jason@redhat.com`（Jason Merrill，`Maintainer: c++`）、`nathan@acm.org`（Nathan Sidwell，`Maintainer: c++`）
  - （可选 CC 原作者 Richard Qin / 报告者）
- 命令原文（须在**你自己的 commit** 上，且 `From:` 是操作员的邮箱；不是演练 commit 的 rehearsal 身份）：
  ```bash
  git format-patch -1 --stdout <commit> > 0001-129335.patch
  git send-email --to=gcc-patches@gcc.gnu.org \
                 --cc=jason@redhat.com --cc=nathan@acm.org \
                 --from='<操作员邮箱>' \
                 0001-129335.patch
  ```
  Subject 约定：首版 `[PATCH]`（`git format-patch` 自动加）；若上一版已发则 `[PATCH v2]`；
  单个补丁不用 `1/N`；subject 去掉 `[PATCH] ` 后 ≤75 字符（演练实测 71 ✓）。
- 正文要写清（contribute.html Submitting Patches 五项）：问题与补丁说明（引 bug 号 `PR c++/129335`）、测试例、
  ChangeLog（就是 commit message 里那段）、bootstrap 与测试的 host/target + 结果、patch 本体。
  `git format-patch` 的邮件正文已经包含后四者，但「bootstrap 与测试结果」需要你在正文里写一句
  （如 `Bootstrapped and regtested on x86_64-pc-linux-gnu with make check-c++-all: PASS/FAIL 数字`）。

## 第 5 步（我 C，可无人值守）：两周后无回复则 ping

- **谁做**：agent C 可在 14 天后自动查（用 `curl` GCC Bugzilla REST / pipermail 存档）+ 起草 ping 邮件；
  发送仍归操作员（同一 smtp 通道）。
- 官方口径（contribute.html 原文）：「If you do not receive a response to a patch that you have submitted within
  two weeks or so, it may be a good idea to chase it by sending a follow-up e-mail to the same list(s).
  ... include a brief summary of the patch and the URL of the entry in the mailing list archive of the original submission.」
- ping 正文要含：补丁摘要 + 原帖在 pipermail 存档的 URL。

## 附：本机已经为「发」准备好的东西（不需要你做的）

- 6 步里除了「密码/签名/点头」三处，其余都已就绪：
  - `git-email` 已装、`/home/nick/.gitconfig` 的 Gmail `[sendemail]` 已有（只缺 `smtpPass`）
  - 格式关已跑通：`git_check_commit.py` OK rc=0，坏提交负例 FAILED rc=1（见 06 号文）
  - format-patch 实测产出 176 行 patch（`evidence/0001-129335-rehearsal.patch`）
  - 收件人邮箱从 MAINTAINERS.yml 解析出
