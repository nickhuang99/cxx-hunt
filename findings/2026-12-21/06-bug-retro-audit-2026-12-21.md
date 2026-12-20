<!-- doc-class: normative -->
# 12-21 笔记 06：至今提交过的每一条上游 bug / 评论的复盘（按「先怀疑自己环境配置」标准重验）

> 依据：操作员 12-21 指示（见 `findings/lessons-compiler-bug-judgement.md`）。本文件**逐条列出**我到
> 目前为止提交过的全部上游内容（issue / 评论），每条都在本机正确配置的环境下**重新跑一遍**、
> 贴原始输出、回答「有没有可能是环境/配置/标准库基线造成的」、给出保留/更正建议。
> 原始输出全文：`findings/2026-12-21/evidence/bug-retro-audit-raw.txt`（66 行，本机 2026-12-21 现跑）。

## 0. 环境基线（本次重验使用的环境）
- `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（GCC 16.2.0 自带 libstdc++，版本 3.4.34+）
- GCC：`/mnt/sda1/gccdev/install/bin/g++` → `g++ (GCC) 16.2.0`；`/usr/bin/g++-11` → `11.4.0`；trunk `/mnt/sda1/gccdev/gcc17-build/gcc/cc1plus`（17.0.0，12-08 构建）
- clang（全部 assertions ON 自建）：13.0.1 / 17.0.6 / 22.1.8 / 23.1.7；另 14/15/16/20/21 仅用于 139387 矩阵
- 每个用例均以 `-std=c++20`（253589 用 `-std=c++26`）+ `-fsyntax-only`（253589 用 `-c`）

## 1. 全部在册提交清单（按提交时间）

| # | 位置 | id / URL | 日期 | 类型 |
|---|---|---|---|---|
| 1 | LLVM #139387 评论 | issuecomment-7533173000 | 2026-12-08 | 评论（已有人开的 crash issue） |
| 2 | LLVM #123414 评论 | issuecomment-7533478379 | 2026-12-08 | 评论（cor3ntin 已开） |
| 3 | GCC Bugzilla 102624 评论 | comment id 902035（c4） | 2026-12-08 | 评论（操作员本人 2021 年报的 bug） |
| 4 | GCC Bugzilla 128612 评论 | comment id 902044（c2） | 2026-12-09 | 评论（他人报告） |
| 5 | GCC Bugzilla 87841 评论 | comment id 902476（c9） | 2026-12-11 | 评论（他人 2018 年报告） |
| 6 | LLVM #253589 | https://github.com/llvm/llvm-project/issues/253589 | 2026-12-17 | **新 issue**（现 state=open，labels: clang/confirmed/crash/regression:22） |
| 7 | LLVM #254375 | https://github.com/llvm/llvm-project/issues/254375 | 2026-12-19 | **新 issue**（open，labels: clang:frontend/accepts-invalid/lambda/diverges-from:gcc） |
| 7b | 上条下的两条评论 | 7859766780 / 7881760905 | 2026-12-19/20 | 补充 godbolt 复现 + 版本边界/引入 commit |

**没有提交过其他 issue 或评论**（12-11~12-21 的 accepts-invalid 候选等均查重后未提交）。

## 2. 逐条重验（原始输出见 evidence 文件；每条回答「会不会是环境/配置搞错」）

### #1 LLVM #139387 评论（clang 13–16 函数模板显式特化 SIGSEGV）
- 复现：`template<class T> void f(T t){}` + `template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}`（完整文件 r139387A.cpp）
- 本次实测：clang13 **rc=139**（SIGSEGV）、clang17 rc=1 干净报错、clang22 rc=1（assertions 捕获 SourceManager.cpp 断言，非 segv）、clang23 rc=1 干净报错；GCC 16/11 rc=1 干净报错。
- 环境自查：**不可能是环境/库问题**——同一文件同 flags 下 clang17 是干净诊断、GCC 也是干净诊断，只有 clang13/14/15 段错误；与 libstdc++ 无关（不 include 任何标准头，纯前端解析）。且原评论**明确标注**这是 crash-on-invalid（[temp.expl.spec]/4 非法输入）且版本范围在升级版一侧反转，与我今天的 4 版本重测一致。
- 建议：**保留**（无更正）。

### #2 LLVM #123414 评论（alias template 里 lambda 的 is_same 为 false）
- 复现：`template<int N> using LN = decltype([](int x){ return x + N; }); static_assert(std::is_same_v<LN<1>,LN<1>>);`
- 本次实测：clang 13/17/22/23 **rc=1**（static_assert failed，报 `(lambda at r123414.cpp:2:37)` 两个源位置相同）；GCC 16/11 **rc=0**。
- 环境自查：这是纯语言语义（`<type_traits>` 仅用于 is_same_v，已确认 4 个 clang 版本的 stdlib 基线一致，且失败发生在 static_assert 而不是头文件报错）；**不是环境**。且当时已核实：标准 [temp.alias]/5 只规定「不同实例化之间不同」，对「同一实例两次」**是空白**（CWG Issue 2794 open），所以评论只陈述实测数据、未断言是 bug。
- 建议：**保留**（措辞已是「data point」，无定性句）。

### #3 GCC Bugzilla 102624 评论（ICE 被 driver `-quiet` 遮蔽 + master 复现）
- 复现：`cases/orig/p102624.C`（操作员 2021 年原报告里的用例）
- 本次实测：gcc16 `cc1plus` 无 `-quiet` **rc=4，打印 `p102624.C:1:25: internal compiler error: Segmentation fault`**；`cc1plus -quiet` rc=0；`g++` driver rc=0（driver 默认加 `-quiet`）；**trunk（17.0.0）cc1plus 无 -quiet 仍 rc=4 ICE**。
- 环境自查：**不是环境**——同一 cc1plus 二进制，仅加/不加 `-quiet` 两个 rc（4 vs 0），且 trunk 同样复现；不依赖标准库版本（用例无 #include）。
- 建议：**保留**（4 条评论之一仍是我。无更正）。

### #4 GCC Bugzilla 128612 评论（他人报告的 rejects-valid）
- 复现：他人原报告里的用例逐字（r128612.cpp）
- 本次实测：GCC 16 **rc=1**（`invalid use of 'auto'`，与其报告一致）；GCC 11 rc=1（`'fn' is not a member of 'type<int>'`，诊断不同但同样拒绝）；clang 17/23 **rc=0**。
- 环境自查：**不是环境**——该用例无外部头，纯语言；GCC 两代拒绝、clang 都接受。报告人的论断 repro 成立。
- **但这条评论有两处措辞问题（12-14 已由操作员指出，见 evidence-record-2026-12-14/04）**：①「I can confirm this is a rejects-valid issue」——我没有定性权；②「all locally built」——没有给 godbolt 可复现链接；③只是同意报告者、无新增信息。**这是本清单里唯一一条格式/纪律不合格的评论**（事实本身没错，但发言方式不合格）。
- 建议：**内容保留；纪律问题已记录为反面教材**，不追加评论（再发只会添噪声）。若操作员认为需要，可由账号持有人在原评论下补一句「please use godbolt link」级别的更正——**交由操作员定**。

### #5 GCC Bugzilla 87841 评论（DR458，gcc 16.2.0 仍拒绝）
- 复现：报告 comment 0 原用例逐字（r87841_exact.cpp）
- 本次实测：GCC 16 **rc=1**（`no declaration matches 'void A<T>::g()'`）；GCC 11 rc=1 同；clang 17/23 **rc=0**。
- 环境自查：**不是环境**——纯语言用例、无头文件；gcc 拒绝 / clang 接受、跨 5 年版本一致。
- **需自纠一处条文引用**：评论里写「[temp.local]/8's current wording」，而**本地 2026-12-02 草案里 [temp.local] 只有 7 段**，相关规则在 **[temp.local]/7 的 Example 6**（注释 `C c; // C is the template parameter, not A's C` 只是 example，不是独立规范句）。当时把段落号引错了。
- 建议：**事实保留**；段落号口径以本地草案为准（/7 Example 6）。不改旧评论，但**今后引条文一律逐字从本地草案取并核对段号**（这已并入硬自检第 5 条）。

### #6 LLVM #253589（clang 22/23 constexpr structured binding -c 断言崩）
- 复现：`constexpr S s{1}; constexpr auto [x]=s; int main(){return x;}` + `clang++ -std=c++26 -c repr.cpp`
- 本次实测（重跑）：clang23 **rc=134**（Assertion in CGExpr.cpp:3715，`Should not use decl without marking it used!`）；clang22 rc=1（CGExpr.cpp:3509 同断言被 crash recovery 捕获）；GCC 16 rc=0 编译过；GCC 11 不支持 `-std=c++26`（rc=1）。
- 环境自查：**不是环境**——该文件不 include 标准库，纯语言前端+CodeGen；失败是 clang 的 `assert()` 而**不是缺头/缺库**；当前上游已打 `confirmed` + `regression:22` 标签（DimitryAndric 定位到 `83331cc9833` 引入）。
- 建议：**保留**（confirmed，无更正）。

### #7 LLVM #254375（clang 17/18/19+ accepts-invalid：lambda 尾置返回类型内捕获）
- 复现：c1（lambda 套 lambda）+ d1（函数版对照），`-std=c++20 -fsyntax-only`
- 本次实测：c1 → clang13 rc=1 / clang17 **rc=0** / clang22 **rc=0** / clang23 **rc=0**；d1 → clang13 **rc=0** / clang17 rc=1 / clang22 rc=0 / clang23 rc=0；GCC 16/11 **c1,d1 皆 rc=1**（`use of parameter outside function body`）。
- 环境自查：**不是环境**——纯语言、无标准头、无库依赖；被拒绝的是语义诊断，而 clang 接受的方向是"放宽"，与头文件版本无关。标准依据：[expr.prim.lambda.capture]/3 要求 simple-capture 所在最内层作用域是 block scope（只有三条例外，均不覆盖尾置返回类型），已从本地 2026-12-02 草案逐字核对。上游已打 `accepts-invalid`。
- 建议：**保留**（附的两条评论是 godbolt 链接与版本边界，均实测）。

## 3. 汇总：环境/配置造成的误报有几条？

**在已提交的 7 个上游条目里，0 条被证实是环境/配置造成的误报**（每条都在正确基线下重跑，rc 与诊断可复现；3 条已被上游接受/确认：#253589 confirmed、#254375 accepts-invalid、#139387 open）。

**唯一一次与环境配置有关的误判（inout_ptr）发生在 12-20 的本地矩阵分析，未提交任何上游内容**；
在提交前被操作员当场拦下并纠正。教训本身已固化（`findings/lessons-compiler-bug-judgement.md`）。

**诚实边界**：本清单只覆盖「已提交的」；未提交的本地分析（如 12-20 inout_ptr 矩阵 v1）中曾出现环境误读，已按同等标准修正为 v2。

## 4. 今后提 bug 前的 5 条硬自检（与 lessons 文档第二节一致）
1. 先问「这么成熟的编译器/库，真会有这么明显的 bug 吗？」
2. 打印并贴出环境基线（`-v` / `--version` / `-E -v` 的 include 首条 / `--gcc-toolchain` / `LD_LIBRARY_PATH`）
3. 反例检索（同类 issue / Bugzilla、官方文档、godbolt 交叉）
4. 最小复现 + 别人能照跑的命令
5. 明确区分「我实测的」与「我推断的」

## 5. 复算
```
cd /home/nick/work/cxx-hunt/findings
cat 2026-12-21/evidence/bug-retro-audit-raw.txt     # 66 行，含每条命令与 rc
```
