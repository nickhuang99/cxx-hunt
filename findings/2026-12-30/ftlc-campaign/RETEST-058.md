# FTLC 0.5.8 复测（HP，2026-12-31 03:xx CST）

## 0.5.8 从哪来（实测）
- releases API：tag `0.5.8` published_at `2026-12-30T18:48:11Z`，10 assets；checksums.txt（502B）实测取到：
  `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13  ftlc-x64-linux`（30,288,192B）。
- **官方 x64-linux 二进制已下载并校验**：sha256 = `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13` 与 checksums.txt 一致（200，30,288,192B）；
  存 `/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux`，`--version` = `ftlc 0.5.8 (x64-linux)`。
- 另从 tag `0.5.8`（commit 5028e2fc99af1d34d73efc2f833dcba5f1f20f1d）源码用 0.5.7 自建 stage1：
  `/mnt/sda2/clangdev/ftlc-0.5.8/ftlc-0.5.8-stage1`，28,891,840B，sha256 `46029b0f9d890503b908911ca027ac2b569f7a09fd4881f755512c2955ac6460`（stage1，非 rtmemo stage2）。
- **两套二进制结果一致**：240 issue compile rc（stage1 vs 官方）0 差异；suite 1706 例两边同为 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0（仅 build 列名不同）。

## 头部结论（口径：compile rc，-O0，不含运行期）
- 240 条 issue：**0.5.7 → 0.5.8 变化 0 条**（逐条 compile rc 完全相同：0.5.8 rc=0 143 / rc=1 97，与 0.5.7 相同；== gcc 也是 55/240 不变）。
- **0.5.7→0.5.8 新回归 0 条；新修好 0 条。**
- 相对 0.5.6（跨两版看）：变化仍是 2 条 —— #1400 修好（0.5.7 起 rc=0）、#1363 改正确拒绝（0.5.7 起 rc=1，gcc=1）。
- 矩阵计数：0.5.5 rc=0 145 / rc=1 95；0.5.6 rc=0 143 / rc=1 97；0.5.7 同 0.5.6；0.5.8 同 0.5.6/0.5.7；gcc 16.2.0 rc=0 90 / rc=1 150。
- 说明：本报告为 **compile rc** 口径；运行期（wrong-code 类）不在 240 条 compile matrix 内 —— 见 §3 今日第三方 wrong-code 的 0.5.8 复验。
- 平台范围：只做 **x64-linux**；a64-linux / a64-macos / x64-windows / wasm 未测，结论不外推。

## suite 1706 例（全量回归 suite，run-suite.sh --jobs 8）
- 0.5.8 官方：`cases=1706 PASS=1694 REGRESSION=0 EXPECTATION-STALE=2 FIXED=10 NEW-FAIL=0 SKIP=0`（13s）。
- 0.5.8 自建 stage1：同样 PASS=1694 REGRESSION=0 FIXED=10 STALE=2（12s）。
- 与 0.5.7 逐行（case_id+verdict 列）比对：**0 差异**；两例 EXPECTATION-STALE 仍为 cpp14-lib-batch-01/02-transparent-operator-functors、cpp23-lib-batch-06/05-range-reference-traits（已归档 #1569 / #1663，0.5.6 起行为变化，非 0.5.8 新）。
- TSV：`suite/baseline/run-0.5.8-stage1.tsv`、`run-0.5.8-official.tsv`；raw JSON：`RETEST-058-raw.json`（stage1）、`RETEST-058-raw-official.json`（官方）。

## 今日第三方回归/错码在 0.5.8 的复验（实测，0.5.5/0.5.6/0.5.7/0.5.8 四版 + g++ 16.2.0）
| issue | 类别 | 0.5.5 | 0.5.6 | 0.5.7 | 0.5.8 | gcc |
|---|---|---|---|---|---|---|
| #1670 tomholz | 0.5.7 回归（rc） | 0 | 0 | 1 | **1（未修）** | 0 |
| #1671 tomholz | 0.5.5 起 rejects-valid | 1 | 1 | 1 | **1（未修）** | 0 |
| #1672 tomholz | 0.5.7 回归 | 0 | 0 | 1 | **1（未修）** | 0 |
| #1673 tomholz | 0.5.7 回归 | 0 | 0 | 1 | **1（未修）** | 0 |
| #1674 rosenk | 0.5.7 回归 | 0 | 0 | 1 | **1（未修）** | 0 |
| #1675 rosenk | 0.5.7 回归（C） | 0 | 0 | 1 | **1（未修）** | 0 |
| #1676 rosenk | 0.5.7 回归 | 0 | 0 | 1 | **1（未修）** | 0 |
| #677 wmamrak | 0.5.7 已修 | 1 | 1 | 0 | **0（保持修好）** | 0 |
| #1677 blagodus | wrong-code（运行期） | 坏 | 坏 | 坏 | **坏（未修）** | 正常 |
| #1678 sadie-f2 | wrong-code（运行期） | 坏（2） | 坏 | 坏 | **坏（未修）** | 2.5 |
| #1679 sadie-f2 | wrong-code（运行期） | 坏（5/4） | 坏 | 坏 | **坏（未修）** | 5/5 |
| #1680 sadie-f2 | wrong-code（-O2 LICM） | 坏 | 坏 | 坏 | **坏（-O2 仍 0 0 0）** | 3 6 9 |
| #1681 sadie-f2 | wrong-code（运行期） | 坏（abcdef） | 坏 | 坏 | **坏（未修）** | def |

结论：**0.5.8 没有修任何一条今日 tomholz/rosenk/sadie-f2/blagodus 的回归或错码**；也没有引入新的 compile rc 回归。

## 回帖
- 0.5.7→0.5.8 无「修好/回归」，240 条 issue 无需回帖；今日第三方 7 条 0.5.7 回归 + 4 条 wrong-code + #1677 已在各 issue 回帖 0.5.8 状态（见 VERIFY-2026-12-30.md）。

## 回帖编号（0.5.8 实测状态，全部用 0.5.8 官方二进制）
- 0.5.7 回归未修：#1670 → 8231600409、#1672 → 8231601713、#1673 → 8231603047、#1674 → 8231604391、#1675 → 8231605857、#1676 → 8231607215。
- 非回归仍失败：#1671 → 8231608605；0.5.7 已修保持：#677 → 8231610021。
- wrong-code 未修：#1677 → 8231611346、#1678 → 8231612726、#1679 → 8231614237、#1680 → 8231615611、#1681 → 8231616969。

## §5 行为横向对比：官方二进制 vs 自建 stage1（nick 要求，2026-12-31 04:xx 实测）

**事实（二进制差异）**
- 官方 `ftlc-x64-linux`：sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`，30,288,192B。
- 自建 `ftlc-0.5.8-stage1`（tag 5028e2f，用 0.5.7 编）：sha256 `46029b0f9d890503b908911ca027ac2b569f7a09fd4881f755512c2955ac6460`，28,891,840B。
- 两者 ELF 头 64B 相同（同为 ELF64 x86-64 静态链接、无 section header），`cmp` 差异字节 24,446,994（占公共前缀 84.6%），首差在字节 97。
- 官方是什么编的：**未查明**（strings 只含 `ftlc 0.5.8` / `FTLC_RTMEMO_*`，无编译器标识字符串；两者都无 GCC/Clang 版本串）。已知差异：官方按 docs/build.md 是 stage2（带 rtmemo 预编译缓存，`FTLC_RTMEMO_RECORD/VERIFY` 在），自建是 stage1（无 rtmemo 构建阶段、体积小 1.40MB）；官方 `strings | grep -c rtmemo`=0（注：rtmemo 相关串以 `FTLC_RTMEMO_` 形式存在，两边都有）。
- 结论：**同源不同构建产物（stage1 vs stage2+rtmemo），sha 不可能相同**。

**1) 跑起来比输出（suite 1706 例，编译成功 1559 例）**
- 每例分别在独立临时目录用官方与 stage1 编译 → 运行 → 比 stdout+stderr+exit status（逐字符）：
  - **-O0：1559/1559 完全相同（diff 0）**；编译 rc 也 0 差异。
  - **-O2：1558/1559 相同，1 例偶发差异**：`cpp20-lib-batch-04/08-p0660r10-stop-token-jthread` 的 `j_ran`（0 vs 1）。复核：该例两二进制在 -O2 下产出**逐字节相同的可执行文件**（sha256 `ef3e82e680873a69c90212c2f2fd5fdc5cf4e6dd65915b53df45de8e237c5825`），各连跑 20 次均 `j_ran=1` 20/20 —— 是并发竞态（jthread 回调与 join 抢时序），非行为差异。
- 二进制产物：**-O0 与 -O2 下 1559/1559 例两边编译出的可执行文件 sha256 逐字节相同**（不是「碰巧输出相同」，是产物相同）。
- JSON 逐例结果：`RETEST-058-behavior.json`（1706 行）。

**2) 诊断文本对比（规范化路径/行号/数字后）**
- suite 编译失败 147 例：**-O0 与 -O2 各 147/147 stderr 文本完全一致（差异 0 条，无示例可贴）**。
- 240 条 issue 的 rc=1 项 97 条：**97/97 stderr 文本完全一致**；240 条全部 rc 也 0 差异。
- （规范化：路径→`<PATH>`、行:列→`<L:C>`、十六进制→`<HEX>`、数字→`<N>`；原始文本另存 `issue-stderr-058.json`。）

**3) 多优化档**
- -O0 与 -O2 均做了：编译 rc 0 差异、产物字节 1559/1559 相同、运行输出 -O0 1559/1559、-O2 1558/1559（1 例竞态，见上）。

**4) 一句话回答 nick**
- **sha 不可能相同（stage1 28.9MB vs 官方 stage2+rtmemo 30.3MB，24,446,994 字节差异）；能保证且已实测的是行为一致：1559 个可运行 case 的 stdout+stderr+exit 在 -O0 下 0 差异（-O2 下 1558/1559，1 例为并发竞态），147 个失败 case 与 97 个 rc=1 issue 的诊断文本 0 差异，且两边编译出的可执行文件在 1559/1559 例上逐字节相同。**

## §6 0.5.8 官方 bootstrap 流程复现（stage1→rtmemo→stage2→stage3→cmp）

- 用 0.5.7 stage1 编译 0.5.8 源码（tag 5028e2fc）得到 stage1（sha256 `46029b0f…6460`，28,891,840B）。
- 照 docs/build.md：`FTLC_RTMEMO_RECORD` 编 `src/tools/train/*.c|*.cpp`（-O0/-O3，102 次，n=102）→ `mkembed --rtmemo build/rtmemo build/gen`（`2992 functions (1591 codes, 1311696 bytes)`，rtmemo.inc 4,734,946B）→ `memo=-DFTLC_RTMEMO_IMAGE=edffa382…4ca01` → stage1 带 $memo 编 src/unity.cpp -static → **stage2**。
- **stage2 sha256 = `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`，30,288,192B —— 与官方 `ftlc-x64-linux` 逐字节相同！**
- stage2 再编 → stage3 同 sha，`cmp build/stage2 build/stage3` identical。
- 结论：**官方流程 = docs/build.md 那条 bootstrap 链，我们复现出来了**。只做 stage1（28,891,840B）与官方（stage2+rtmemo，30,288,192B）的差正是 rtmemo 预编译缓存（~1.4MB）。日志 `/mnt/sda2/clangdev/ftlc-0.5.8/flow.log`（03:29:15 start → 03:29:47 done，32s）。
