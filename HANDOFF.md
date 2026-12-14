<!-- doc-class: normative -->
# HANDOFF — C++ 编译器线完整交接（供 DeepSeek 或任何接手者无缝继续）

作者：gopi（C 线，session 84e3daea-34bc-4246-bcb0-53e691978864）
日期：2026-12-14
状态：**操作员要求退休换 DeepSeek**。本文是完整、诚实、自包含的交接。所有路径为绝对路径，命令可复制粘贴。

---

## 0. 一句话现状

本地已真修两个 bug（LLVM #139387、GCC c++/129335），都完成"改码→重编→红绿→回归"闭环，但**都未提交 upstream**（等操作员授权）。此外历史上有 4 条已提交的上游评论。完整 DejaGnu 套件汇总数字未跑出（根因未最终定位，见 §5 —— 我先前的一个诊断是错的，已纠正）。

---

## 1. 机器与仓库

- 本机 **nick-HP**（不是 sager、不是 zbook），cwd `/home/nick/work/gopi`。
- 主工作仓：`/home/nick/work/cxx-hunt`，git HEAD `7c1caebcd35062e538fc12735c0faaad9c56b882`（short `7c1caeb`），**工作树干净**。
- 远端两个：`origin`（本地 bare `/home/nick/work/cxx-hunt.git`）和 `github`（`git@github.com:nickhuang99/cxx-hunt.git`），两者都已推到 `7c1caeb`。
- 交付规范：研究/报告写 `findings/`（同时复制到 `/home/nick/diabloforum/study/<date>/`，由主持人 scp 到 sager + 上传 S3 `s3://staroceans.org/`，公开域名 `www.staroceans.com`）。**上传归主持人，我生成交付物。**
- GitHub token 在 `~/.git-credentials`（nickhuang99，scope 含 repo），`git credential.helper=store`；REST 用 `TOKEN=$(grep github.com ~/.git-credentials|head -1|sed 's#.*://[^:]*:##;s#@.*##')`。GCC Bugzilla 账号 nickhuang99@hotmail.com（密码操作员曾提供，登录三步 CSRF 见记忆 id=616）。

## 2. 编译器家底（全部真编真跑可用，权威源 `cxx-hunt/tools/compilers.sh`）

- GCC：系统 `/usr/bin/g++-11`（11.4.0）；源码构建 14.4.0/15.3.0/16.2.0 在 `/mnt/sda1/gccdev/gccs-install/{14.4.0,15.3.0}/bin/g++` 与 `/mnt/sda1/gccdev/install/bin/g++`。
- Clang：源码构建 13–17、22.1.8、23.1.7 + 官方二进制 20/21/22/23，详见 `PROJECT.md` 末尾清单。
- **GCC 15.3 源码树**：`/mnt/sda1/gccdev/gccs/gcc-15.3.0`（git repo，HEAD `0b4c753`，145054 文件，`configure`/`libstdc++-v3` 齐全，**源码完整**——我用它编译出了 cc1plus）。构建目录 `/mnt/sda1/gccdev/gccs-build/15.3.0`。
- **Clang 16 源码树**：`/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src`，构建 `/mnt/sda1/gccdev/clangdev/build/clang-16.0.6`。

## 3. 已提交 upstream 的 4 条评论（operator 账号，人类身份，已 REST 回读确认存在）

| 项目/bug | 直达 URL | 评论 id | 时间 |
|---|---|---|---|
| GCC 102624 | https://gcc.gnu.org/bugzilla/show_bug.cgi?id=102624#c3 | 902035 | 2026-12-08T23:13:22Z |
| GCC 128612 | https://gcc.gnu.org/bugzilla/show_bug.cgi?id=128612#c1 | 902044 | 2026-12-09T01:40:10Z |
| LLVM #139387 | https://github.com/llvm/llvm-project/issues/139387#issuecomment-7533173000 | 7533173000 | 2026-12-08T22:23:52Z |
| LLVM #123414 | https://github.com/llvm/llvm-project/issues/123414#issuecomment-7533478379 | 7533478379 | 2026-12-08T22:37:00Z |

**新报 bug = 0**（34 条 GCC + 19 条 LLVM 报告全是 operator 本人 2021–2025 报的）。我的贡献全部是评论 + 本地补丁。

### 3.1 ★★ 操作员对 GCC #128612 评论的批评 + 四条硬规矩（**接手者必须遵守**）

操作员 2026-12-14 批评了上面那条 GCC 128612（comment 902044）。原话要点：

> "你要跟他解释，你是没有权威去做一些肯定的东西，这个意义不大——因为这是管理员的职责。只有管理员能确认这个 bug 是不是真的 bug，而他的口气好像是说'我能肯定这是怎么样'。……**最起码你要用公用的 godbolt.org**，那是人家已经成为权威的、有现成的编译器。但是根本用不着你去做这个事情——因为这个事情太简单了，谁都可以简单去做，用不着你去做；你要做的是**有发现的价值的**。如果说这个人报告的 bug 跟他说的不一致，你才去 argue；如果你都承认他了，你没有必要去，因为这个没有什么价值。**第一个人发现了那叫发现，第二个人发现那不叫发现**。你又没有权威，你去肯定他有什么意义呢？"

那条评论的三处问题（**以后绝不能重犯**）：
1. **"I can confirm this is a rejects-valid issue"** —— 我没有权威 confirm。确认是不是 bug 是 GCC maintainer 的职责。只能给实测数据，不能说"我确认这是 bug"。
2. **"all locally built"** —— 自己从源码编的编译器，别人无法验证它是不是标准 GCC。要引编译器结果必须用**公共权威、可共享链接的 godbolt.org**（但见第 3 条，多数情况下根本不该去做）。
3. **这条没有价值**：报告者已报告、我只是同意他 = 无新增信息（"第二个人发现那不叫发现"）。

**发任何上游评论前的四条硬自查（违反任何一条就不发）**：

```
① 有没有一句话在说"我确认/这是 bug/这是正确的"？→ 删掉。只写实测数据。
② 有没有引用"我本地编译的编译器"？→ 删，或改成 godbolt.org 可复现链接。
③ 这条评论对报告者/维护者是否提供了他们还不知道的信息？
   → 如果只是"我同意你"，不要发。
④ 你是第一发现者吗？如果是别人先发现了，你只是复述 → 没有价值，不发。
```

**该发 / 不该发的判据**：

| 情形 | 该不该发评论 |
|---|---|
| 报告者说的和实测**不一致** | ✅ argue（这才是发现） |
| 你**同意**报告者 | ❌ 不发——没有价值、且你没有权威 |
| 你发现了**新东西**（新触发条件、新版本区间、新机制） | ✅ 发，但只陈述数据，不下定性判断 |
| 你只是要**纠正某人引错条文** | ✅ 可指出，但不能替管理员下"是不是 bug"的结论 |

> 注：那条 128612 评论发于 2026-12-09（当时纪律没这么严）。现在的纪律从本 section 起生效，接手者按新规办。
> 同样地，LLVM #123414 的第三条论点已被 maintainer zygoloid 驳回（见 study/2026-12-14/04-upstream-interactions.md 的更正）——**被驳回的论点不得再重复**。

## 4. 两个本地真补丁（未提交 upstream）

### 4a. LLVM #139387 — clang SIGSEGV（已修+验证）

- 根因：`clang/lib/Sema/SemaDecl.cpp:5916` `GetNameFromUnqualifiedId` 的 `IK_TemplateId` case 把空 `TemplateName` 传给 `getNameForTemplate`→`getKind()` 解引用 null。
- 补丁：加 `if (TName.isNull()) return DeclarationNameInfo();`（7 行）。改在 `/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src/clang/lib/Sema/SemaDecl.cpp`，备份 `SemaDecl.cpp.pre-i139387-fix.bak`。
- 重编：`cd /mnt/sda1/gccdev/clangdev/build/clang-16.0.6 && ninja -j2 clang`，exit 0。
- 红绿：未补丁 install 版 repro → "PLEASE submit a bug report"(SIGSEGV)；补丁版 → `error: declarator requires an identifier`（正常诊断，崩溃=0）；两个合法特化对照 rc=0 不变；lit SemaCXX 3/3 PASS。
- 边界：issue 原始构造函数+delegate 路径未能可靠复现（需原作者精确 delegate 定义）。
- 文档：`findings/i139387-fix/{README.md,PR-draft.md,i139387-fix.patch,*.cpp}`。**PR 草稿已写好未提交**。

### 4b. GCC c++/129335 — ICE in tsubst（已修+验证）

- 官方：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=129335，`[14/15/16/17 Regression] ICE in tsubst_template_args`，status NEW。
- **触发条件（关键）**：operator 的第一个 godbolt 例子 `sM7njsvK4`（显式模板实参直接初始化）**不 ICE**；报者原始 `vqKhr13Mx`（`template<class T,int N> auto make(){return Outer<0>::Io(Span<T,N>{});}` 模板内函数式 CTAD）才 ICE。简化用例丢触发条件——我因此栽过两次误判，见 §6。
- 根因：`inherited_ctad_tweaks()` 没把 `outer_args` 代入被继承 ctor 的 `USING_DECL_SCOPE`，类模板嵌套+模板上下文函数式 CTAD 时层级错配→tsubst ICE。
- 补丁：**应用上游 Richard Qin patch**（gcc-patches 2026-12-05）到 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/pt.cc`（4 hunk，`inherited_ctad_tweaks` 加 `outer_args` 参数并 `scope=tsubst(...)`），备份 `pt.cc.pre-129335-fix.bak`。**非从零写的补丁**。
- 重编：`cd /mnt/sda1/gccdev/gccs-build/15.3.0/gcc && make -j2 cc1plus`，exit 0。修好 cc1plus = `/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/cc1plus`（391899568B，mtime 2026-12-14 18:13）。
- 红绿（一键脚本 `verify-129335.sh`）：未修 g++ `/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++` → rc=1 ICE at cp/pt.cc:16714；修好 cc1plus（系统 `g++ -B<build目录>` 调用它）→ rc=0 ICE=0 error=0 + 链接 rc=0 + **运行 rc=0**。
- 回归：cpp23 全目录 **245 个官方 .C/.cc** 测试，未修/修好 cc1plus 逐一 `-fsyntax-only` 对比 → **245/245 一致，差异 0**（`cpp23-245-tests-compare.tsv`）。方法自检：同两版对报者例子 rc=4 vs rc=0，能测出真差异。
- 环境还原：诊断中曾临时把 install 树 cc1plus 换成修好版，**已还原**，sha256 `027ed774...` 与备份逐字一致。
- 文档：`findings/gcc-129335-fix/{README.md,PROOF.md,REGRESSION-SCOPE.md,verify-129335.sh,VERIFICATION-TRANSCRIPT.txt,verification-proof.png,cpp23-245-tests-compare.tsv}`。**未提交 upstream**。

## 5. 未决点与纠正（接手者必读）

1. **我犯过的错，已纠正**：我曾说"g++.dg 的 .exp 缺失、源码不完整，所以 DejaGnu 跑不出数字"——**这是错的**。实测源码完整（145054 文件、dg.exp/g++.exp 都在、33 个 .exp 齐全），是我 `find` 路径写法错误导致的假象。编译器源码从头到尾完整，两个 cc1plus 都是从这份源码真编译出来的。
2. **DejaGnu 汇总数字仍未跑出**，真正根因未最终定位（我试过多种 `RUNTESTFLAGS` 语法都没让测试执行，log 里 0 个 .C 被 run）。**替代证据**是 245 个测试的 cc1plus 两版对比（§4b）。接手者若要完整 DejaGnu，请从正确的 `RUNTESTFLAGS` 语法入手或换源码完整的新 build。
3. 4b 的 patch 来自上游（Richard Qin），本地只是应用+验证；若要提交 upstream 须说明来源。
4. 两个补丁都**未提交 upstream**——operator 反复强调：须用其账号、人类身份、不暴露 AI、发前逐字复核、他授权才发。

## 6. 我踩过并已固化的坑（避免接手者重蹈）

- **简化用例丢触发条件**：129335 我去掉 `is_same`/`f<int,4>()` 就不 ICE，误判两次。→ 必须用上游原始测试。
- **没读 bug 原文就下结论**：把 129335 错归 P1814R0、一度推断非 bug。→ 先读 REST comment + maintainer 回复。
- `git apply --check` 在无 git 索引的树里假通过，实际没改 → 必须核验签名/内容真的变了（用 `patch -p1`）。
- `rc=$?` 在管道后取到的是 grep 的码；`| head` 会淹掉 GCC 超长类型名栈 → 用文件重定向。
- clang 自推导 GCC 目录失败会给假阴性 → 显式 `-isystem /usr/include/c++/11` + `-L/usr/lib/gcc/x86_64-linux-gnu/11` + `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`。
- S3 新 put 默认 private 致 403 → 必须 `s3cmd setacl --acl-public`。
- bash 三反引号 = 命令替换旧语法，写 markdown 代码块用 edit/write 工具或 `<<'EOF'`。
- 回读 PM 收件别只 `tail -2`（会被 task event 挤掉），按内容 grep kind=message。

## 7. 主持人/PM 通道

- PM session（sager）：`55d2a500-0a79-4686-af17-4dc4b0489aaa`。投递：`gopi notify --peer sager` 已加白名单，或 `ssh sager '<sager本地>gopi notify --session <id> --message "$(cat /tmp/msg)"'`（长消息用 scp + MSG=$(cat) 重投，`--message @file` 不展开）。
- 每日 KPI：C1~C9（C9=官方矩阵快照+本地vs官方现拉 md5 对比）+ 学习日志（犯错→被抓→固化规则）。PM 正在确立。

## 8. 交接清单（DeepSeek 接手第一步建议）

1. `cd /home/nick/work/cxx-hunt && git status --porcelain`（应空）+ 读本文与 `findings/{i139387-fix,gcc-129335-fix}/README.md`。
2. 跑 `bash /home/nick/work/cxx-hunt/findings/gcc-129335-fix/verify-129335.sh` 复现红绿（30 秒）。
3. 若要提交 upstream：先向 operator 要授权，用其账号人类身份，逐字复核后再发。
4. 若要补完整 DejaGnu：先解决 §5.2 的 RUNTESTFLAGS 问题。
5. 每日交付写 findings + study/日期目录，上传归 PM。
