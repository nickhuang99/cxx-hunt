# clang 报错位置错位（报成 iostream:17~22 随机列）根因报告 — 2026-12-29

结论一句话：**不是动态库被链接错，是 clang 自身的 use-after-free**——`TemplateIdAnnotation` 在 lambda 体内语句解析时被 `Parser::DestroyTemplateIds()` 提前释放，随后 `Sema::GetNameFromUnqualifiedId()` 读取悬空指针拿到的 `TemplateNameLoc` 是垃圾值，于是错误位置落到随机文件/行/列（内存块被 iostream 的词法数据复用故显示 iostream）。仅影响**诊断文本**，不影响编译结果正确性（该程序本身非法，rc=1 稳定）；但在 clang 13–15 上同一 UAF 表现为 SIGSEGV（rc=139），是崩溃。

## 1. 五个问题逐条回答

### Q1 动态库到底加载了谁？—— 没有加载任何 GCC 目录里的 .so
证据 `artifacts/clang-loc-evidence/clang-ldd-readelf.txt`（readelf -d + ldd 全量）：
| clang | NEEDED 关键项 | RUNPATH | ldd 里 libstdc++/libgcc_s 实际路径 |
|---|---|---|---|
| 23.1.7 (build 树) | libstdc++.so.6, libgcc_s.so.1, libm, libz, libzstd, libc | `$ORIGIN/../lib:$ORIGIN/../lib/x86_64-unknown-linux-gnu:` | /lib/x86_64-linux-gnu/libstdc++.so.6、/lib/x86_64-linux-gnu/libgcc_s.so.1 |
| 22.1.8 | 同上 | `$ORIGIN/../lib:` | /lib/x86_64-linux-gnu/... |
| 20.1.8 / 21.1.8 (full) | 同上 | `$ORIGIN/../lib` | /lib/x86_64-linux-gnu/... |
| 17.0.6 | 同上 + libtinfo | `$ORIGIN/../lib` | /lib/x86_64-linux-gnu/... |
| 14.0.6 | 同上 | `$ORIGIN/../lib` | /lib/x86_64-linux-gnu/... |
| 13.0.1（/usr/local 系统包装） | libclang-cpp.so.13, libLLVM-13.so | `$ORIGIN/../lib` | /usr/local/lib/libclang-cpp.so.13 → /lib/x86_64-linux-gnu/libstdc++.so.6 |
- `LD_DEBUG=libs` 跑 clang-23 全量：`calling init` 只有 ld-linux / libc / libgcc_s / libm / libstdc++ / libzstd / libz，**0 个 /mnt/sda* 的 .so**；`search path` 里出现的 /mnt/sda1/... 只是 clang 自己 bin/../lib 校验，最终未命中任何 .so。
- `objdump -T`：clang-23 与 clang-22 引用的最高 `GLIBCXX_3.4.30` = 系统 libstdc++ 的版本，**不需要** GCC16.2 的 `libstdc++.so.6.0.36`（GLIBCXX_3.4.36）；两边完美匹配。
- 反证：`/mnt/sda1/gccdev/install/lib64/libstdc++.so.6 -> libstdc++.so.6.0.36` 存在但**从未在 clang 进程的 ldd 输出里出现**。

### Q2 'GCC Runtime Library Exception' 字样从哪来
- `grep -c 'GCC Runtime Library Exception' /usr/include/c++/12/iostream` = **2**（第 17 行、第 21 行）；`grep -c ... clang-23` = **0**。
- 是 clang 诊断显示源码行时的“源码摘录”（`-fno-caret-diagnostics` / `-fno-show-source` 可关掉），来源于 `/usr/include/c++/12/iostream` 第 17~22 行的注释——那正是被错报的位置。

### Q3 错位且随机（MALLOC_PERTURB_、ASLR 影响）的根源
- 同一文件连跑 5~6 次，位置分布 iostream:17:23 / 22:2 / 17:66 / 17:35 / 20:8 / 17:64（clang-23）；clang-22 得 33:8 / 38:3 / 30:41 / 38:18 / 30:36 / 34:28；clang-20/21 同族（见 `loc-matrix-6runs.txt`）。
- `MALLOC_PERTURB_=0/1/255` 得 21:61 / 21:43 / 20:1；关闭 ASLR（`setarch -R`）**连续 3 次固定为 17:20** → 说明读的是**被释放并复用的堆内存**，其内容取决于开启堆分配与 ASLR。
- **valgrind 直接抓到 UAF**（`valgrind-uaf-excerpt.txt`）：
```
Invalid read of size 8
   at clang::Sema::GetNameFromUnqualifiedId(clang::UnqualifiedId const&)
   by clang::Sema::HandleDeclarator(...)
   ...
 Address 0xaa028a8 is 24 bytes inside a block of size 136 free'd
   by clang::Parser::DestroyTemplateIds()
   by clang::Parser::ParseStatementOrDeclaration(...)
   by clang::Parser::ParseCompoundStatementBody(bool)
   by clang::Parser::ParseLambdaExpressionAfterIntroducer(...)
```
- 上游源码定位（clang 23.1.7 源码树 `llvm-project-23.1.7.src/clang`）：
  - 释放点 `lib/Parse/Parser.cpp:587 Parser::DestroyTemplateIds()` —— 在 `ParseStmt.cpp:81`（`ParseStatementOrDeclarationAfterAttributes` 之后）由 `MaybeDestroyTemplateIds()` 触发：`if (!TemplateIds.empty() && (Tok.is(tok::eof) || !PP.mightHavePendingAnnotationTokens())) DestroyTemplateIds();`
  - 读取点 `lib/Sema/SemaDecl.cpp:6044 Sema::GetNameFromUnqualifiedId`，`case IK_TemplateId:` 行 6151 `TemplateName TName = Name.TemplateId->Template.get(); SourceLocation TNameLoc = Name.TemplateId->TemplateNameLoc;` —— `Name.TemplateId` 就是已被释放的 `TemplateIdAnnotation*`。
  - 触发条件：显式特化声明里的模板实参包含一个 lambda，且 **lambda 体内有至少一条语句**（`decltype([]{return 0;})` 走 `ParseCompoundStatementBody` 内层 `ParseStatementOrDeclaration`，其中 `MaybeDestroyTemplateIds()` 认为「本语句结束，不再有 pending annotation」而把外层声明的 template-id annotation 也一起销毁了）。空 lambda 体 `decltype([]{})`（e1.cpp）**不复现**（报在 v4.cpp:3:17 正确位置）；无 lambda 的 `decltype(1+1)` 不复现；无 `#include` 时也「看起来正确」——那是垃圾值恰好映射到原文件 offset 3（AST dump: `loc {offset:3,line:1,col:4}`），仍是 UAF 但位置不显眼。带 `#include <iostream>` 时垃圾 offset 765 落到 iostream 第 17 行第 64 列。
- 受影响版本（本机 9 个 clang 实测 v4.cpp）：
  - clang 13.0.1: **SIGSEGV（rc=139，有 crash backtrace）** 稳定 3/3
  - clang 14.0.6: 前端 exit 139 稳定 3/3；clang 15.0.7: exit 139 稳定 3/3
  - clang 16.0.6: `v4.cpp:3:12: error: declarator requires an identifier`（稳定，不同的错误路径，未崩）
  - clang 17.0.6: `error: no function template matches...` 无文件/行（稳定，位置=invalid）——看起来「没乱」是因为它打印 `<invalid loc>` 被省略
  - clang 20.1.8 / 21.1.8 / 22.1.8 / 23.1.7: 随机错位（上面数字）
  - GCC 16.2.0: 正确报 `v4.cpp:3:17`，无此问题。

### Q4 影响面：只影响诊断文本，不影响正确性
- 该程序**本身非法**（`template<> void f<decltype([]{return 0;})>` 的实参闭包类型与参数不匹配）→ clang 必然退出 1，6/6 次 rc=1；`-c v4.cpp` 也 rc=1 且**不产生 .o**。
- `-E`（预处理）rc=0 正常（6/6）。
- 合法程序不受影响：v10.cpp（合法 lambda 模板特化）valgrind **0 次 Invalid read**，rc=0；v11.cpp（合法 lambda NTTP）0 次 Invalid read，rc=0。
- 结论：这是 **diagnostic-only 的内存安全缺陷（读已释放堆内存）**；程序被正确拒绝（接受/拒绝的判定没坏），但 13–15 上 UAF 造成 SIGSEGV 崩溃，属于真 bug（上游值得报：clang 13-15 crash + 17-23 位置错位）。
- 不会影响生成的代码 / 运行结果。

### Q5 证据文件
全部在 `/home/nick/work/cxx-hunt/findings/2026-12-29/clang-loc-evidence/`：
- `clang-ldd-readelf.txt`（Q1 的 readelf/ldd 全量表）
- `loc-matrix-6runs.txt`（各版本 6 次运行的位置）
- `loc-extra-measurements.txt`（rc、-E、MALLOC_PERTURB_、ASLR、grep 字样、iostream 17-22 行）
- `astdump-loc.json.txt`（AST dump 里 FunctionDecl loc 是垃圾 offset 765→iostream:17:64）
- `valgrind-uaf-excerpt.txt`（UAF 栈与 free 栈）
- 最小复现 `v4.cpp`（3 行），变体 v4noinc.cpp / vt4.cpp / e1.cpp / e4.cpp / v10.cpp / v11.cpp。

## 2. 最小复现（3 行）
```cpp
#include <iostream>
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```
命令：`clang-23 -std=c++20 -fsyntax-only v4.cpp`（连跑 5 次看位置变化）。

## 3. 上游查重（2026-12-29，GitHub API 实测）
同一根因（`MaybeDestroyTemplateIds` 提前销毁 TemplateIdAnnotation）上游已有在案的 PR / issue：
| 上游 | 状态 | 描述 |
|---|---|---|
| llvm/llvm-project **PR #230513**（关闭、合并 2026-10-10T02:40:19Z，提交者 saschwartz） | merged | 「[clang][Parse] Delay template-id destruction in NTTP default arguments」——非类型模板参数带约束占位类型（`C auto`）且默认实参含 lambda 时 UAF；修法=在默认实参期间加 `DelayTemplateIdDestructionRAII`。评论里 saschwartz 自述「this was a targeted fix, I did not do an exhaustive search」；zyn0217 说「should reconsider the value of that eagerly-destruction optimization」 |
| llvm/llvm-project **PR #221102**（AZero13，2026-09-04，**open**） | open | 「[Clang][Parse] Fix heap-use-after-free when cleaning up TemplateIds」——深嵌套 statement expression 下 `MaybeDestroyTemplateIds()` 销毁仍被 token 持有的 annot_template_id，错误恢复读 TemplateNameLoc 时崩。cor3ntin 认为修法不对、应在 `mightHavePendingAnnotationTokens` 处修 |
| llvm/llvm-project **PR #77698**（2024-01-10，**open**） | open | 「[clang][parse] Fix UAF in MaybeDestroyTemplates」，来源于两个 oss-fuzz（23204 / 52018） |
| llvm/llvm-project **PR #89494**（2024-04-23 合并） | merged | 「Don't always destroy template annotations at the end of a declaration」——修掉「lambda in default template argument + type constraint」的一类；说明 2020 PR #45239（commit 6163aa96）引入的「激进销毁」优化已反复出 UAF |
| 直接查「显式函数模板特化实参含 lambda」的 issue | 未查到 | 我们的最小复现（`template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}` + `#include <iostream>`）在 GitHub 搜索中无对应条目；#230513 覆盖的是 NTTP 默认实参一类、#221102 是 statement expression 一类，我们的是**模板实参里的 lambda** 这一类（同根因不同触发面） |

结论：这是**已知根因（TemplateIdAnnotation 提前销毁）的新触发面**。是否提新 issue/给 #221102 或 #230513 补评论，等 nick 定（且须带 5W1H 过审 + 不代署名）。

## 4. 决定性检查：#230513 的修复是否已在我的 23.1.7 源码树里？（2026-12-29，实测）

**结论：不在。** 我的 23.1.7 源码树不含 #230513（`Delay template-id destruction in NTTP default arguments`）的修复。
- #230513 = merge_commit `53191d4a39ea`，日期 2026-10-10T02:40:18Z，改动 3 文件：`clang/docs/ReleaseNotes.md`(+4)、`clang/lib/Parse/ParseTemplate.cpp`(+5)、`clang/test/Parser/cxx2a-constrained-template-param.cpp`(+26)。核心是在 `Parser::ParseNonTypeTemplateParameter()` 的默认实参解析处加：
  `std::optional<DelayTemplateIdDestructionRAII> DontDestructTemplateIds; … DontDestructTemplateIds.emplace(*this, /*DelayTemplateIdDestruction=*/true);`
- 我的树 `llvm-project-23.1.7.src/clang/lib/Parse/ParseTemplate.cpp`：
  · 行 659 的 `DontDestructTemplateIds` 在 **`Parser::ParseTypeParameter()`**（行 596 起，类型参数 `template<class T = ...>`）里 —— 那是 2024 年 PR #89494 就有的旧改，**不是** #230513；
  · 行 824 起的 **`Parser::ParseNonTypeTemplateParameter()`** 内 grep `DelayTemplateId|DontDestruct` 零命中（只有 `TemplateParameterDepthRAII`）；#230513 的补丁不在。
  · `DelayTemplateIdDestructionRAII` 机制本身在（`include/clang/Parse/Parser.h:7965`，`bool DelayTemplateIdDestruction` 在 Parser.h:7945），用在 `ParseTypeParameter`（ParseTemplate.cpp:659）与 `ParseDecl.cpp:7762`，未用在 NTTP。
- GitHub API `compare/53191d4a39ea...release/23.x` → status=diverged, ahead=537, behind=13533 → **53191d4a39ea 不在 release/23.x 里**（23.1.7 从该分支出，故未含此 backport）。
- 由此可判：
  1) 我们的触发面（显式函数模板特化实参含 lambda，`template<> void f<decltype([]{return 0;})>...`）本来就不是 #230513 那一条（那是 NTTP `C auto V = []{...}` 默认实参）；
  2) 且我的 23.1.7 是 **#230513 修复之前** 的代码状态 → 与「已修复还出错」无关；与 #221102 / #77698 同族（`MaybeDestroyTemplateIds()` 在语句末尾销毁仍被后续 Sema 使用的 template-id annotation 的 use-after-free），而且 #221102 也仍 open（2026-09-04 提，作者提案修法与 cor3ntin 意见不一）。
  3) 所以「在 23.1.7 上复现 UAF」不是「已知 bug 已修还出错」，而是「已知同族根因在 release/23.x 仍存在（#221102/#77698 未合、#230513 未 backport）」。
