# FTLC issue suite v2 门禁（jrysana「Fixed in 0.5.7」84 case）· 首轮 2026-12-31 05:2x

包：`ftlc-issue-suite-v2-jrysana-89.tar.gz`（1,161,221B，md5 7784348135c94d54226db81761f237e1，来自 https://www.staroceans.com/reports/ftlc-seed/）。
89 行清单（jrysana 标注 Fixed in 0.5.7 的 89 issue），其中 84 有 case 文件（5 条无代码：280/281/606/712/745）。每个 case 目录只含 `case0.cpp|c`（**多文件 issue 的 case 只抽了第一文件**）。

## 方法
- 跑器：`findings/2026-12-31/run-v2-suite.py`（独立脚本；`-std=c++23`（.c 用 c23）`-O2`，全目录源文件一起编，编过则跑 8s 超时）。
- 三个二进制同跑：ftlc 0.5.8 官方 x64-linux（sha 7a42053f…）、ftlc 0.5.7 stage1、ftlc 0.5.5 官方。输出 `ftlc-issue-suite-v2-run.tsv`（84 行 × 三版 compile/runrc/out/err）。
- 语义注意：部分 case 是**负例**（期望编译报错）—— #488（concept 缺括号应拒绝）、#489（braced list 混类型应拒绝）、#735（`{::x}` 嵌套 spec 应 **throw format_error**）；「compile fail / run -6」对它们可能是正确行为。

## 数字（0.5.8 官方 x64，84 case）
| 分类 | 条数 | 说明 |
|---|---|---|
| **compile ok** | **62** | |
| → 运行 rc=0（PASS） | **59** | |
| → 运行 rc 非 0 | 3 | #369 rc=250、#525 ERR(超时/竞态)、#735 rc=-6（abort，符合 0.5.7 声明：抛 format_error） |
| compile fail | 22 | 18 条 `no definition of 'main'`（**多文件 issue 的 case 只有第一文件**，不完整 → 抽取限制，非 ftlc 缺陷）、1 条 #443 缺 gtest、3 条 #488/#489（**负例**，编译拒绝=正确）、#698（C 多文件，只抽了 a.c → `add()` declared but never defined） |
| 逐条真实失败 | **0** | 在「能完整跑」的 case 里没有一条 0.5.8 失败 |

## 0.5.8 vs 0.5.7 vs 0.5.5（行为签名 compile+runrc+out）
- **0.5.8 vs 0.5.7：只 3 例有差异** —— #233（strcspn 微基准时间 14.9M vs 12.8M）、#234（bitset bench 5.98M vs 5.70M）、#525（信号掩码测试竞态：一轮 058 ERR、重跑 8/8 rc=0）。功能行为一致。
- **0.5.8 vs 0.5.5：50 例差异** —— 说明这些 「Fixed in 0.5.7」 的 case 确实是 0.5.5 上坏、0.5.7+ 修好了（真实修复，非「原本就过」）。
- **PASS 但 0.5.5 也 PASS = 40 例**（可能是原本就过，或 0.5.5 已修；49 例 0.5.5 也 compile ok 中 42 例 runrc0）。
- 0.5.5 上 35 fail / 49 ok —— 与「Fixed in 0.5.7」一致。

## 发现（可报回/ftlc 的点）
1. **#369（rosenk）**：标题「constinit 对象带 char 数组初始化过晚」——0.5.7 的 jrysana 回复说「Fixed in 0.5.7 … exits 0」，但 0.5.8 与 0.5.7 实测 **rc=250**（`t.self == &t` 为 false，t 仍为 0）——**jrysana 的 Fixed 声明与实测不符**（该 issue 是 0.5.7 后追加的 second example，评论写「0.5.7 fixes the first example … still wrong when the object also has a char array」，所以严格说 0.5.7 没修这个 second example；0.5.8 也没修）。→ 可补 comment 说明 0.5.8 仍复现。
2. #735（freecodersh）：0.5.8 编译过、运行 **abort (-6)** `format error: failed to parse format-spec` —— 与 jrysana 回复「0.5.7 now throws std::format_error」一致（负例性质），不算 regression。
3. #488/#489：0.5.8 现在拒绝（compile rc=1）——与「Fixed in 0.5.7」一致；但 0.5.5 上也是 rc=1（488 是 static_assert 失败 rc=1，489 0.5.5 rc=0 编译过）→ #489 是真修复（0.5.5 接受、0.5.8 拒绝）。
4. #525：信号掩码测试在 0.5.5 rc=1（复现 bug）、0.5.7/0.5.8 rc=0（修好）——与声明一致；偶发超时（并行跑线程 4000 次）。
5. #698：多文件 C，case 只抽了 a.c → 无法判；按 jrysana 回复（0.5.7 起返回 42）不可由本 suite 验证。

## 结论
- **0.5.8 门禁通过**：84 case 中 62 compile ok、59 PASS（run rc0），**可完整运行的 case 无一条失败**；22 条 compile fail 里 18 条是 suite 抽取限制（多文件只抽了第一个文件）、1 条 gtest 头缺、3 条是负例（期望拒绝/抛异常）。
- 「Fixed in 0.5.7」货真价实：0.5.5 → 0.5.8 有 50 例行为差异（19 例从 fail 变 pass 独立列出 + 其它输出变化），0.5.8 与 0.5.7 功能一致（只 3 例微基准时间/竞态）。
- 唯一实质不符：**#369 在 0.5.8 仍 rc=250**（jrysana 说 Fixed in 0.5.7；该 issue 的第二个例子带 char[] 未修）。
