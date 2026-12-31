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
- [x] N5. 从 GCC Bugzilla 最新 bug 入手学习（operator 指引）✅ 2026-12-08
  - 产出 `findings/bugzilla-128612-triage.md`：查最新 bug（REST 排序参数全失效，
    改用 quicksearch 命中）+ 8 编译器矩阵（clang 全接受/GCC 全拒绝）+ 5 变体二分
    把触发条件缩小到四者合取（模板类×alias=lambda调用×NTTP×实例化）
  - **下一步 N6**：核对 bible 条文确认 rejects-valid → 可在 128612 下补评论（新提交练习）
  - 教训：查最新 bug 用 quicksearch 或单条 id 探测，别用 REST order/creation_time_gt（被忽略）

- [x] **N7. 用官方 reporter 列表检验我此前的 bug 判定** ✅ 2026-12-08（operator 指引）
  - 数据源 `rest/bug?reporter=nickhuang99@hotmail.com`：34 条，OPEN 11（UNCONFIRMED4+NEW6+ASSIGNED1）
  - **抓出两处实质错误**：①104091/104113 被我误判"ICE 已修复"——实为 diagnostic bug（官方 keyword
    证实），104091 GCC16.2 实测仍报同样错误、官方 NEW；根因是拿了目录里同名不同用例。
    ②101402 "已修"代码对（commit 79802c5dcc0）但官方状态仍 DUPLICATE。
  - 六处吻合：102624/99505/102721/102728/104255/104358 与官方 keyword 一致
  - 已修订 gcc-pr-verification.md 三处结论 + 更正记忆 id=621
  - 教训：关键词判品类、状态+原始用例双验证、用报告者原始留言用例而非目录同名文件

- [x] **N6. 128612 条文核对完成** ✅ 2026-12-08
  - `[expr.prim.lambda.general]` 无 "shall not appear in unevaluated operand"（P0315R4 已移除）
    → `decltype([]{return 0;}())` 合法；`[temp.arg.nontype]` 要求 converted constant expression，
    实参 10 满足 → **确认 rejects-valid，标准站 clang 一边**
  - 落 findings/bugzilla-128612-triage.md 第八节
- [x] **N8. 128612 评论已提交** ✅ 2026-12-09T01:40:10Z
  - REST 回读评论 1→2，我的 1843 字符完整；bug last_change 同步更新
  - **第四份上游提交**，且是"查最新 bug→学习→实测→提交"完整闭环第一例
  - 登录踩坑"需两次 GET 才拿到非空 token"已更新记忆 id=616
- [ ] **N9.（当前步，next）等 4 份提交的 maintainer 反馈**
  - 每轮查一次：LLVM #139387/#123414、GCC 102624/128612 有无新评论
  - 收到反馈则 24h 内响应（回应质疑/补证据/修论证）
  - 无反馈时不硬造任务——可从 open bugs reported by me（11 条）里选下一条做判读

- [ ] 已提交任务 01a25873-a646（清查5条僵尸in_progress行成果归属，纯调查）— 等 worker/operator 执行
- [ ] N4. GCC 侧提交草稿整理（原 N4）
- [ ] N5. GCC 侧提交：PR102624 的 `-quiet` 遮蔽机制是原创发现，按 GCC 官方
  bugzilla/contribute 流程整理后提交（草稿在 upstream-report-materials.md）
- [ ] N6. 从 bible 更新入手找**下一个**候选 bug：对比旧条文 vs 最新草案的 feature，
  用 14 编译器矩阵验证，走完整 learn→discover→confirm→submit 闭环

## 每日固定学习 KPI（操作员 2026-12-09 20:15 指令，独立考核）

> 学习是独立 KPI，与 bug 进度并行，不以"等 maintainer 反馈"为由停学。
> 每天产出一份 `findings/bible-notes-YYYY-MM-DD.md`，commit+push，主持人在次日 20:15 按量核对。

- **L1 ISO 标准**：每天 ≥1 个完整 clause / ≥20 个 HTML 页面（`/mnt/sda3/diabloforum/cxx`），
  每页记条款号 + 关键英文原文摘录 + 与在追 bug 的关联（无关联写"今日无关联"）。
- **L2 cppreference**：每天 ≥10 个条目（`/mnt/sda3/diabloforum/cpp/en/cpp/`），
  单列一节"cppreference 条目 + 与标准条文的对照"，优先挑与当天 bug 相关的特性。
- **L3 反哺 bug**：每个新 bug 判定书附 ≥1 条条文号 + 原文摘录，不只靠三家编译器一致；
  4 个已定性 bug（102624/99505/102728/lambda 别名 CWG2794）的条文升级 4 天内完成，每天 ≥1 个。
- **第一份**：`bible-notes-2026-12-10.md`，2026-12-10 20:15 前交，含真实页数/条目数。 ✅ 已交（commit 0ce8548，L1 精读 [temp.alias] 全 clause + L2 十条目 + L3 三层判据；正文 KPI 已 notify 主持人 session f8a1a660 message f53de00c3f6382e4 落地 1078 字符）
- 上报正文已投递主持人（sager session f8a1a660，message 0badd6a9，1428 字符回读确认）。
- **第二份**：`bible-notes-2026-12-11.md` ✅ 已交（commit abf8167/ac92e89），L1 精读 `[expr.prim.req]` 族 9 页 + L2 十条目 + L3 PR102728 四环条文铁证链，正文投主持人 message 7ae8b439cbed0875。
- **第三份**：`bible-notes-2026-12-12.md` ✅ 已交（commit ff03b3b），L1 精读闭包类型 + decltype/unevaluated 两族 22 页 + L2 十条目 + L3 用 `[expr.prim.lambda.closure]/1` + `[dcl.type.decltype]/1` + `[expr.context]/1` 逐字条文把 PR99505 升级为 ICE 缺陷（闭包唯一 + decltype 不求值 4 环）；4 bug 条文升级进度：102624 待、99505✅、102728✅、lambda 别名 CWG2794✅。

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

## 长期 to-do（操作员 2026-12-18 04:15 指令，碰到再研究，不勉强）

- [ ] **cppreference 可点击运行例子**：站点 `{{example}}` 自带「Run this code」按钮，前端 gadget
  `ext.gadget.ColiruCompiler` 把代码 POST 到 `https://godbolt.org/api/compiler/<id>/compile`
  （filters.execute=true）拿回执行输出；「Share」走 `/api/shortener`。研究社区里写得好的可运行例子的
  写法约定（`compiler=` 提示、`|p=true` Possible output、stdlib/标准档位选择）→ 用到我们后续提交里。
  机制已记 study/2026-12-18/09-todo-and-godbolt-run-mechanism.md。

## 长期行为准则（操作员 2026-12-21 指示，源于 inout_ptr 误判）

报任何 bug / 上游评论 / 矩阵结论前，必走 5 条硬自检并在报告留痕：
1. 先问「这么成熟的编译器/库真会有这么明显的 bug 吗？」——先反思自己哪里搞错
2. 贴环境基线（-v / --version / -E -v 的 include 首条 / --gcc-toolchain / LD_LIBRARY_PATH）
3. 反例检索（upstream / Bugzilla / 官方文档 / godbolt）
4. 最小复现 + 别人可照跑的命令
5. 明确区分「实测」与「推断」
详见 findings/lessons-compiler-bug-judgement.md；记忆 id=26253。

## cppreference 例子节奏（操作员 2026-12-25 21:50 指示：把例子加倍）
- 空缺基数：401 个「空 {{example}}」候选（12-23 扫；本地镜像 cpp-20250209 逐页复核仍是 401 个 "Reason: no example"，0 个已补）。
- 新节奏（从 12-26 起）：**每日 ≥12 页**（原 ≥5-6 页，加倍）。
- 访问纪律（GOPI.md §10 第 12/13 条）：只用 API，请求间隔 ≥3-5s，一轮 ≤10 请求，
  遇 403 停手冷却；基本内容读本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/<path>.html`，不访问官网。
- 每页流程：本地镜像挑页 → action=query 验空 → 写 example → 8 编译器语法 + gcc16.2 真编真跑 → 提交 →
  回读 revid → action=parse 验渲染无模板泄漏（|output= 字面量 0、{{ 0）→ 链接带 ?cb=。
- 每页 ~2 个 API 请求（验空 + 提交/回读/parse 合并到少数请求）→ 12 页约 24-36 请求/天，分 2-3 批做，批间隔 ≥30 分钟。

### 镜像更新决策（操作员 2026-12-26 05:54）
- **不更新 cppreference 本地镜像**：官网 Cloudflare 人机验证/限流极严，重抓有 IP 黑名单风险；本地镜像(2025-02-09)与 starocean 上的一致，够用。
- 两步工作流：① 本地挑 candidate（/mnt/sda3/diabloforum/cpp-20250209，不做大规模官网搜索）② 只有最后一刻确认/提交才调官网 API（验空→提交→回读→parse），每请求间隔 ≥3-5s、一轮 ≤10。

### 本地全库候选扫描（2026-12-26，本地镜像 6640 html 实测）
- `grep -rl 'Reason: no example' cpp --include='*.html'`（cwd=/mnt/sda3/diabloforum/cpp-20250209/en）= **954 页**
  （12-23 的「401」是子集扫描，非全库；以后以 954 为本地基数，仍须官网 API 逐页验空才算真空缺）。
- 分布 top：container/mdspan 44、experimental/ranges 33、utility/functional 28、ranges/chunk_view 20、
  io/basic_streambuf 18、ranges/enumerate_view 17、experimental/simd 15、utility/expected 14、atomic/atomic_ref 13。
- 优先级：先挑小页、规则清楚的（atomic/*、chrono/*、utility/expected、container/* 简单成员函数），
  mdspan/experimental/simd 这类需要 C++23/26 与专门编译器的后置。

### 12-26 候选表更正与选页（PM 2026-12-26：归一化下划线后 904 条）
- 候选表 findings/2026-12-26/cppref-noexample-candidates.tsv = **904 条数据**（905 行含表头），md5 477f514b1ea2d71e0010affb516cb1ac，commit 966e6d5。
  旧 920 版作废（扣漏 16 条带下划线的已提交 title）。
- 首批 12 页（本地 cpp-20250209 实测版本年份）：
  · cpp/atomic/atomic_fetch_xor（C++11）、cpp/atomic/atomic/notify_all（C++20）、cpp/atomic/atomic/notify_one（C++20）、
    cpp/atomic/atomic_flag/notify_all（C++20）  —— 4 页
  · cpp/chrono/day/formatter、cpp/chrono/weekday/formatter（C++20）、cpp/chrono/month_weekday/formatter（C++20） —— 3 页
  · cpp/utility/functional/ranges/less、ranges/greater（C++20）、bit_and_void（C++14）、
    reference_wrapper/reference_wrapper（C++11）、copyable_function（C++26，需 -std=c++26） —— 5 页
  共 12 页；atomic_fetch_max（C++26）留到下一批（需 gcc16.2 -std=c++26，12-25 已验可跑）。
- 口径：先本地写 12 个 .cpp + matrix，最后才逐页官网「确认」（每页 1-2 请求）。

## FTLC 部分（2026-12-30/31）

### 官方 bootstrap 构建流程（一手核实，2026-12-31）
- 出处：源码仓库 `docs/build.md`；**实测复现**见 `findings/2026-12-31/ftlc-build-repro.md`。
- 链：**seed = 上一版 ftlc**（CI cache `ftlc-<VERSION>`）→ `mkembed`/`mkimage`（由 seed 编；失败回退 g++-14）→ `seed -std=c++23 -O3 -Wall -Wextra -Wno-unused-parameter -Isrc -Ibuild/gen src/unity.cpp -static -o build/stage1` →
  **rtmemo**：`FTLC_RTMEMO_RECORD=… FTLC_NOCACHE=1 build/stage1 $o src/tools/train/*`（-O0/-O3 各一遍）→ `mkembed --rtmemo build/rtmemo build/gen` →
  `memo=-DFTLC_RTMEMO_IMAGE=$(sha256sum build/gen/rtmemo.inc|cut -c1-64)` → `build/stage1 $flags $memo … -o build/stage2` →
  `build/stage2 $flags $memo … -o build/stage3` 且 **`cmp build/stage2 build/stage3` 必须相同**。
- **官方 `ftlc-x64-linux` = stage2**（`its SHA-256 matches checksums.txt`）；官方无 reproducible 声明。
- 无 seed 时第一推动：`g++ -std=c++23 -O0 -w -Isrc -Ibuild/gen -o build/stage0`（build.md 写 **GCC 14 or later**）→ stage0 造 stage1 → 再走 rtmemo → stage2。
  **本机实测**：g++ 14.4.0 **ICE**（`src/front/sema_library.cpp:4285` Segmentation fault，-O0）；**g++ 16.2.0 成功**（stage0 66,700,600B sha `ebc78f55…`）。
- 0.5.8 实测（两条 seed 路）：seed=0.5.7 stage1 → stage2 sha `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13` 30,288,192B **== 官方**；
  seed=g++16.2 stage0 → stage1 不同 sha（28,891,712B `42a0a6e0…`）但 rtmemo 相同（`memo edffa382…`）→ stage2 **仍 == 官方**。stage2==stage3 identical。

### 经验教训（务必记）
- 只做到 **stage1** 的后果：28,891,840B vs 官方 30,288,192B，差 ~1.4MB（= rtmemo 预编译缓存 + stage2 重编），**sha 不同**，但**不是「做错」是「做少了」**。
- **sha 一致不是判据，行为一致才是**（nick 2026-12-31）。自建 stage1 与官方二进制：同源码、不同构建阶段，sha 不可能相同。
- 行为一致的验证法（已做成实测，见 `findings/2026-12-30/ftlc-campaign/RETEST-058.md §5`）：
  a. 240 条 issue compile rc（-O0）逐条比（0 差异）；
  b. suite 1706 例 verdict 逐行比（PASS 1694 REGRESSION 0，0 差异）；
  c. **1559 个可运行 case 各自独立临时目录编译→运行，比 stdout+stderr+exit（-O0 1559/1559 相同，-O2 1558/1559，1 例 jthread 竞态）**；
  d. **编译产物可执行文件 sha256 逐例比（-O0 与 -O2 均 1559/1559 相同）**；
  e. 诊断文本（规范化路径/行号/数字后）：失败 147 例 147/147 相同、240 条 rc=1 的 97/97 相同。
- 复现官方流程本身就是最强验证：**stage2 sha == checksums.txt 逐字节相同**（2026-12-31 实测）。
- 参考公开报告：https://www.staroceans.com/reports/ftlc-official-bootstrap-investigation-20261230.md 、https://www.staroceans.com/reports/ftlc-official-build-public-verification-20261230.md

## FTLC issue 硬规矩（nick 2027-01-01 04:3x 邮件，逐字照抄；所有 worker 必须遵守）

一、硬规矩
1. 每条 issue 的 **Flags** 必须是 `-std=c++23` 或 `-std=c++26`；复现命令、godbolt、变体表里的每个 cell 都必须是这两个之一。凡以 `-std=c++17/-std=c++20/-std=c++14/-std=c++11/-std=gnu++20` 为主 flag 的，**一律不得提交**。
2. 「accepts / leaks / usable / is accepted」型（ftlc 接受了本该拒绝的代码）——若只在 c++17/20 下出现，属 docs/differences.md「Every -std=c++ below c++26 compiles C++23」设计范围，发了会被判 by design 再关一次。只发「在 -std=c++23 或 -std=c++26 下 ftlc 错（reject 合法代码 / ICE / wrong code）」的。
3. 自查三问（每条提交前必须都能答「是」并写进正文）：① Flags 是否 c++23 或 c++26？② 该 repro 在 -std=c++23 -O0 下是否 ftlc 报错 / gcc16.2 与 clang 接受？③ 它是不是「较早标准才有」的行为？是 → 不发。
4. 若某 bug 是在低 std 扫描中发现的，必须先做 c++23 复测：在 c++23 下同样失败才发（正文只写 c++23 结果）；c++23 下通过的，记进扫描报告、不发。

二、背景
- rysana-os 账号级 block 至 2027-01-01T14:15:00Z；被 jrysana 关的 50 条里 40 条首 flag 低于 c++23 —— 这就是被 block 的根因。
- 解禁后先发 Q1→Q3→Q4→Q5→Q6→Q7→Q9（7 条草稿 Flags 全是 `-std=c++23 -O0`，PM 已逐条复核 7/7 合格）。
- 20:00 CST 总账必须有一节「C++23 合规」：新提 issue 里 c++23/26 flag 占比 = 100%，低 std = 0。
