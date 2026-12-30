# FTLC 0.5.7 复测（HP，2026-12-30 23:5x）

## 0.5.7 从哪来（实测）
- releases API：tag 0.5.7 published 2026-12-30T15:24:23Z，assets 8 个；官方 checksums.txt：`ftlc-x64-linux` sha256 `b8077dbda8b938508c9f225ef264512b1f9ce184f72baf5b6abd67557f0de793`。
- 官方 x64-linux 二进制下载在 HP 网络被限速（~1.3MB/s→~6MB/min，14 分钟只到 3MB，job 已停，未校验官方二进制）；改用 `/home/nick/work/ftlc-upstream` 的 tag `b4d0130`（0.5.7 源码，docs/changes.md 首节 0.5.7）按 docs/build.md 已生成的 `build/stage1`：`ftlc 0.5.7 (x64-linux)` 28,745,344B，拷贝到 `/mnt/sda2/clangdev/ftlc-0.5.7/ftlc-0.5.7-stage1`。**官方二进制 sha 校验未做**（网络阻塞，如实记）。
- 2026-12-30 23:30 CST tag b4d0130 已在盘上，`upstream-head.txt` 追加 b4d0130。

> **头部结论（口径：compile rc，不含运行期）**：240 条 issue 的 compile rc 在 0.5.6→0.5.7 间只变 2 条（#1400 修好 / #1363 改正确拒绝），**新回归 0 条**；suite 1706 例 REGRESSION 0 / NEW-FAIL 0。此口径是 **compile rc**，**不含运行期行为**（运行期回归未逐条重跑，不在该结论范围内）。

## ① 三版本 matrix（我们 240 条 issue，API author:nickhuang99 全量 240 条 #1180–#1640，每条第 1 个代码块，按 body 里 -std=c++NN，缺省 c++20）
- 0.5.5 / 0.5.6 / 0.5.7（+ gcc 16.2.0）各编一次，compile rc 记录在 `RETEST-057-raw.json`。
- 与 0.5.6 比：**变化仅 2 条**：
  - **#1400 修好**（C++23 container adaptor formatter：0.5.6 rc=1 `incomplete type std::tuple_size<std::queue<…>>` → 0.5.7 rc=0，gcc=0）。
  - **#1363 变严（非回归，是 0.5.7 跟标准）**：C++23 `std::range_formatter` 接受非 formattable 的 T；0.5.5/0.5.6 rc=0，0.5.7 rc=1（`call to deleted default constructor of std::range_formatter`）——gcc 也是 rc=1，所以是从「错接受」修成「正确拒绝」。
  - 其余 238 条 0.5.6→0.5.7 编译行为不变。（240 条 = 0.5.7 rc=0 143 / rc=1 97；0.5.6 rc=0 143 / rc=1 97；0.5.5 rc=0 145 / rc=1 95。**更正 2026-12-31**：此前本行误写为 148/92、150/90、147/93，与 `RETEST-057-raw.json` 逐条计数不符；按 raw JSON 逐条重算即本行数字，0.5.8 复测时同脚本复算一致。）
- 相对 0.5.5 的累计：0.5.5→0.5.7 修好 3 条（#1297、#1376、#1400），0.5.6 已修的 5 条（#1297/#1376/#1377/#1378/#1379）在 0.5.7 仍保持修好；0.5.5 错接受、0.5.6/0.5.7 已正确拒绝 5 条（#1332/#1377/#1378/#1379/#1363）。
- **0.5.7 新回归：0 条**（0.5.6 rc=0 → 0.5.7 rc≠0 的没有）。
- 说明：#1363 的 rc=0→1 不计回归（gcc=1，正确拒绝）；「0.5.7 compile rc == gcc」计数 55/240（0.5.6 53、0.5.5 47）。

## ② suite 1706 例
- `suite/run-suite.sh --ftlc …/ftlc-0.5.7-stage1 --jobs 8`：**cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0，15s**。
- 对比 0.5.6 基线：0.5.6 是 PASS 1697/REGRESSION 2（旧期望）/0.5.5 是 1704/0。0.5.7 新 FIXED 10 例：cpp11-batch-01/n2255-type-traits、cpp23-lib-batch-10/basic_string-assign_range、replace_with_range、assign_range、append_range、cpp23-lib-batch-12/17-forward、cpp23-lib-batch-13/08-queue-formatter、10-std-formatter-queue、cpp23-lib-batch-16/pq-formatter、cpp26-lib-batch-02/p2870r3-remove-reserve-noarg。
- 2 例 EXPECTATION-STALE（旧期望与 0.5.7 行为变化，非缺陷）：cpp14-lib-batch-01/02-transparent-operator-functors、cpp23-lib-batch-06/05-range-reference-traits。
- TSV 落 `suite/baseline/run-0.5.7-stage1.tsv`；raw JSON `RETEST-057-raw.json`。

## ③ 三条修好的运行期复核（HP 四家）
- #1400：0.5.7 rc=0 输出 `int=[[1, 2]]`，gcc 16.2.0 带 gcc16 headers 同样 `int=[[1, 2]]`（早先用默认头 gcc 报缺 <format>，加 -isystem 16.2.0 后一致）。
- #1297：两者均编译 rc=0 无输出（deprecated reserve() 无参重载可编译）。
- #1376：两者均输出 `234`。

## PM 复核后的三点补正（2026-12-31 00:2x）
### a) 「0.5.7 新回归 0 条」的口径
比的是 **compile rc**（每条第 1 个代码块、按正文 -std=c++NN 缺省 c++20、-O0），**不含运行期**：没有逐条运行全部 240 例，所以「0 新回归」只覆盖编译期接受/拒绝，不含运行结果/崩溃类回归。运行期只复核了 3 条已修（#1400/#1297/#1376）。
### b) 2 例 EXPECTATION-STALE 逐条说明（为什么是旧期望、不是 0.5.7 缺陷）
两条都**是 0.5.6 就已变化（0.5.7 未改变）**，原因是 ftlc 0.5.6 的库头与 0.5.5 不同；旧期望是 0.5.5 时期写的、现在 0.5.6/0.5.7 与 gcc/clang 一致。

1. `cpp14-lib-batch-01/02-transparent-operator-functors`（`-std=c++14`）：case 第 66 行 `static_assert(std::is_same<std::less<int>::first_argument_type, int>::value)`。
   - 实测：**gcc 16.2.0 -std=c++14 rc=0、clang 23.1.7 rc=0**（libstdc++-16 的 `bits/stl_function.h` 给 `std::less<int>` 保留了 deprecated 的 `first_argument_type`，见 stl_function.h:137）；ftlc **0.5.5 rc=0**；但 **ftlc 0.5.6 与 0.5.7 rc=1**：`no type named 'first_argument_type' in 'std::less<int>'`。
   - 结论：这是 **ftlc 0.5.6 起的行为变化**（0.5.6 的 `std::less<int>` 不再提供该 deprecated 嵌套 typedef，0.5.7 继承），与 gcc/clang 相反 → 严格说不是「旧期望/非缺陷」，而是 **0.5.6 引入、0.5.7 仍存在的一个与 gcc/clang 不一致点**（旧 case 期望按 gcc/clang 写的，所以表现为「旧期望」，但实质是 ftlc 违规——[depr.function.objects] 在 C++14 仍要求 `first_argument_type`，C++20 才移除）。→ **可能应作为新 issue 提交**（待 PM 裁决；属未列入 240 条的新发现）。
2. `cpp23-lib-batch-06/05-range-reference-traits`（`-std=c++23`）：case 第 13 行 `std::ranges::range_common_reference_t<V>`。
   - 实测：**gcc 16.2.0 rc=0、clang 23.1.7 rc=0**（libstdc++-16 `bits/ranges_base.h:548-551` 写明 LWG 3860「range_common_reference_t is missing」已加，见注释）；ftlc **0.5.5 rc=0**；**ftlc 0.5.6 / 0.5.7 rc=1**：`'std::ranges::range_common_reference_t' does not name a type`。
   - 结论：同上，**ftlc 0.5.6 起缺失该 typedef（0.5.7 仍缺）**，gcc/clang 有（LWG 3860 已入标准草案 + libstdc++ 实现）→ 实质是 ftlc 缺 `range_common_reference_t`（0.5.6 回归），不是「旧期望」；→ **可能应作为新 issue 提交**（待 PM 裁决）。
- 两条的 manifest 备注（pre-0.5.6 expectation）写于 0.5.6 时，结论「旧期望不是缺陷」**经本轮复核不成立**（因为 gcc/clang 都接受，是 ftlc 0.5.6 起偏离标准），已在 RETEST-057 此处更正。
### c) #1363 的口径（避免误读为撤 issue）
#1363 是「ftlc 接受了非法程序」（std::range_formatter 对 non-formattable/cv-qualified T）。0.5.7 让 ftlc **拒绝**它（`call to deleted default constructor of std::range_formatter`，gcc 也拒）——**这是修好了（已修 fixed）**，不是「我们撤回 issue」也不是「改标签」；已在 #1363 评论区写明（8226057862）。issue 本身保持 open 直到 maintainer 关闭。
### d) 二进制来源口径
官方 0.5.7 x64-linux 资产 sha256 `b8077dbd…0f0de793` **未校验到**（GitHub 资产在 HP 出口限速）；我们全部复测用的是 **从 tag b4d0130 自建的二进制**（`/home/nick/work/ftlc-upstream/build/stage1`，`--version` = ftlc 0.5.7 (x64-linux)），不是官方 x64-linux 二进制。官方 sha 未校验一事已在 §0 如实写出。

### 复核后追加（2026-12-31 00:5x）
- 第 1 条（first_argument_type）已归档到已有 issue **#1569**（我们 12-30 从 cpp14-lib 批次提的，标题即「typed std::plus<int>/std::less<int>… lack required member typedefs」）——不是新 issue；已在 #1569 留 0.5.7 状态评论。0.5.5 rc=0 / 0.5.6+0.5.7 rc=1 这一变化写在该评论里。
- 第 2 条（range_common_reference_t）查重 0 命中 → **新 issue #1663**（LWG 3860；godbolt P3qvvjEdM；gcc/clang rc=0、ftlc 0.5.5 rc=0、0.5.6/0.5.7 rc=1）。
- 因此 suite 的 2 条 EXPECTATION-STALE（0.5.6 已在 manifest 标）实际都源自 **0.5.6 的库头变化**（0.5.7 未变），且两条都与 gcc/clang 不一致 → 不是「旧期望」，是 ftlc 0.5.6 起的行为偏离（一条已有 #1569、一条新 #1663）。此更正推翻了 manifest 原备注的「非缺陷」定性。

## 平台范围声明（PM 2026-12-31 00:18 提醒）
本次 0.5.7 复测**只在 x64-linux** 上做（自建二进制 tag b4d0130）；**没有实测 0.5.7 的 a64-linux 二进制**，因此本报告与任何结论**不外推到 ARM/a64**（a64-linux、a64-macos、x64-windows、wasm 均未测）。
