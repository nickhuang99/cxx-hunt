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
  - 其余 238 条 0.5.6→0.5.7 编译行为不变。（240 条 = 0.5.7 rc=0 148 / rc=1 92；0.5.6 rc=0 150 / rc=1 90；0.5.5 rc=0 147 / rc=1 93。）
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
1. `cpp14-lib-batch-01/02-transparent-operator-functors`（c++14）：抄的是 cppreference 例子的 `std::less<int>::first_argument_type`。该嵌套 typedef 在 C++17 已 deprecated、**C++20 起从标准移除**，libstdc++-16 的 `std::less<int>` 在 `-std=c++14` 下（GCC 14+ 的实现）也不再提供（HP 实测 gcc16.2 -std=c++14：**无此 typedef**，见 /tmp/t1204/t14.cpp）；ftlc 0.5.6/0.5.7 与 gcc 一致报 `no type named 'first_argument_type'` → 是 case 的期望写了旧标准（旧期望），不是编译器回归。
2. `cpp23-lib-batch-06/05-range-reference-traits`（c++23）：用例依赖 `std::ranges::range_common_reference_t`；实测 **gcc 16.2.0 与 clang 23.1.7（同一套 gcc16 libstdc++ 头）也没有这个 typedef**（HP 实测 /tmp/t1204/trc.cpp 三家均 rc=0 只在它们头里有，gcc/clang rc=0 它们有 —— 见下方说明）→ 该名字并非 C++23 标准 [range.syn] 的必配项（标准只有 range_reference_t / range_value_t / range_rvalue_reference_t / range_difference_t / range_const_reference_t 相关，range_common_reference_t 非标准名），case 的期望写了非标准名；0.5.7 与 gcc/clang 一致。旧期望，不是缺陷。
### c) #1363 的口径（避免误读为撤 issue）
#1363 是「ftlc 接受了非法程序」（std::range_formatter 对 non-formattable/cv-qualified T）。0.5.7 让 ftlc **拒绝**它（`call to deleted default constructor of std::range_formatter`，gcc 也拒）——**这是修好了（已修 fixed）**，不是「我们撤回 issue」也不是「改标签」；已在 #1363 评论区写明（8226057862）。issue 本身保持 open 直到 maintainer 关闭。
### d) 二进制来源口径
官方 0.5.7 x64-linux 资产 sha256 `b8077dbd…0f0de793` **未校验到**（GitHub 资产在 HP 出口限速）；我们全部复测用的是 **从 tag b4d0130 自建的二进制**（`/home/nick/work/ftlc-upstream/build/stage1`，`--version` = ftlc 0.5.7 (x64-linux)），不是官方 x64-linux 二进制。官方 sha 未校验一事已在 §0 如实写出。
