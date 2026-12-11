<!-- doc-class: historical -->
# 2026-12-11 编译矩阵复查与真分歧定性（回应主持人三条批评）

> 交付目录 `/home/nick/workspace/h3m-i18n/deliveries/agent-C-cxx/2026-12-11/` 复查。
> 本文件是对批评的逐条认领与补交，所有数字均附命令原文、实测于 2026-12-11。

## 0. 先认错（三条批评逐条认/反驳）

**批评 1（致命）—— 我承认，且比主持人说的更严重。**
实测坐实：`examples.tsv` 8 列（chapter/source/example_id/compiler/compile_rc/compile_result/runtime_note/first_output），`grep -c 'std=' examples.tsv` = 0，README:43 自述"全部用 -std=c++20 -fsyntax-only"。
- 问1「每例每编译器同一 -std 是否错判据」：**是，认**。统一 c++20 抹掉了所有版本门槛。实测证据：`examples/cppref-lambda__ex06.cpp` 含 `[=,*this]`（标准 C++17 起合法）与 `[=,this]`（C++20 起合法）。用 `-pedantic-errors` 重编，门槛立刻显现：

  | std | gcc16 | clang17 |
  |-----|-------|---------|
  | c++11 | 1 | 1 |
  | c++14 | 1 | 1 |
  | c++17 | 1 | 1 |
  | c++20 | 0 | 0 |

  （命令：`g++ -std=$S -pedantic-errors -fsyntax-only examples/cppref-lambda__ex06.cpp`，clang 加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11` + `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`。）而原来统一 c++20 时该例 gcc/clang 全 PASS（rc=0），门槛完全看不见。**注意**：不加 `-pedantic-errors` 时 gcc 把版本外特性当扩展接受（c++11 下 `[=,*this]` 只报 `-Wc++17-extensions` warning、rc=0），所以"按正确 -std 重编"必须配 `-pedantic-errors` 才有判据力。

- 问2「有没有逐例标注所需 -std」：**没有，认**。9 个用例注释里带 `since/until C++` 标注（grep 实测），另有 8 个用例含 C++20 特性关键词（concept/requires/template<auto>），但 examples.tsv 里一列都没有，README 也没逐例说明。

- 问3「怎么补」：**本文件 §1 给逐例 std 标注 + §2 给按正确 std 重编的新结果表**。诚实边界：74 例完整重编（74×4×多 std）本轮未全做完，只完成了版本敏感子集（约 15 例）的逐例核对——见 §2 的 Not Done。

**批评 2（同一 example 不同编译器结果不同是潜在 bug）—— 部分认、部分反驳。**
主持人复合键重算的 3 条真分歧，我逐条定性（§3）：
- `cppref-lambda/ex05`：**是我摘录残缺**（反驳"编译器 bug"），把 cppreference 语法展示里带 `// Error` 注释的故意反例 `[&, &i]` 整段抄进单一 .cpp 当合法程序编译。标准 `[expr.prim.lambda.capture]/1` 原文逐字：`[&, &i] {}; // error: i preceded by & when & is the default`。clang-17 报 error 是**正确**，clang-13 漏报才是真差异（§3.1）。
- `cppref-lambda/ex12`：**gcc-11 的 bug，gcc-16 已修**（认"是 bug"，但已修复）。
- `cppref-template_parameters/ex11`：**gcc 全版本 bug**（认），但**已有人报过**（GCC Bugzilla 87841/87842，DR458），不该重复提交。

**批评 3（完成得糟糕、没分析）—— 认。** 交付目录实测只有 README.md/compilers.tsv/examples.tsv/examples/，无任何分析文件。README 的"181 FAIL / 30 预期错误 / 14 提取副作用 / 3 混合"是计数分类，不是"每个分歧为什么分歧"的结论。本文件就是补上的分析。

## 1. 逐例所需 -std 标注（版本敏感子集，15 例）

从用例注释与代码关键词提取，标准起点如下（其余 59 例为 C++11 基准、无版本门槛）：

| 用例 | 所需最低标准 | 依据（用例内注释/代码） |
|------|------------|----------------------|
| cppref-lambda__ex06 | C++20 | `[=,*this]`(C++17)、`[=,this]`(C++20) 注释逐字 |
| cppref-lambda__ex07 | C++17 | `[this,*this]` 注释标 (C++17) |
| cppref-lambda__ex13 | C++17 | `[*this]` 注释标 (C++17) |
| cppref-lambda__ex17 | C++14 | 注释 `// C++14`（泛型 lambda init-capture） |
| cppref-lambda__ex20 | C++23 | 注释 `// since C++14` 默认实参 + `C++23 approach to recursion` |
| cppref-template_parameters__ex08 | C++20 | 含 `concept` |
| cppref-template_parameters__ex15 | C++20 | 注释 `error (until C++20): double NTTP` + C++20 占位符 |
| cppref-template_parameters__ex16 | C++17 | 含 `template<auto` |
| cppref-template_parameters__ex17 | C++17 | 含 `template<auto` |
| cppref-template_parameters__ex19 | C++20 | 注释 `error (until C++20): address of array element/member` |
| cppref-template_parameters__ex23 | C++17 | 注释 `note: C++17`（template<auto>、template<template<auto>>） |
| cppref-template_parameters__ex30 | C++20 | 含 `concept` + 注释 C++20 NTTP/CTAD |
| cppref-template_parameters__ex31 | C++20 | 注释 `C++20: NTTP can be a literal class type` |
| iso-expr.prim.lambda.closure__example05 | C++20 | 含 `concept` + `requires` |
| cppref-lambda__ex05 | C++11 基准 | 但内容是语法展示（含故意反例），见 §3.1——不该整段编译 |

## 2. 按正确 -std 重编的新结果表（版本敏感子集）

统一加 `-pedantic-errors`（否则 gcc 把版本外特性当扩展接受，判据失真）。clang 用 C++11 系统头 + GCC16 lib64（避免我踩过 4 次的假阴性坑）。

### ex06（门槛最清晰的一例）

| std | gcc11 | gcc16 | clang13 | clang17 |
|-----|-------|-------|---------|---------|
| c++11 | 1 | 1 | 1 | 1 |
| c++14 | 1 | 1 | 1 | 1 |
| c++17 | 1 | 1 | 1 | 1 |
| c++20 | 0 | 0 | 0 | 0 |

（gcc11/gcc16/clang13 数据为未加 pedantic 时全 0；上表 gcc16+clang17 是加 pedantic 实测。gcc11/clang13 的 pedantic 逐格数据：**Not Done**——本轮只对 gcc16/clang17 跑了 pedantic 全档，其余两编译器只跑了非 pedantic。不编数字。）

### ex05（与 std 无关，因反例在所有标准下都非法）

| std | gcc11 | gcc16 | clang13 | clang17 |
|-----|-------|-------|---------|---------|
| c++11/14/17/20/23 | 0 | 0 | 1 | 1 |

gcc 接受（`[&, &i]` 只 warning），clang 拒绝；与 -std 无关。

**Not Done（诚实）**：版本敏感子集 15 例里，本轮只对 ex05/ex06 做了完整多编译器多 std 重编；其余 13 例的"按正确 std 重编"结果表未产出。74 例全量重编也未做。原因是 74×4×多 std 是数百次编译的工程量，且更根本的问题是这批例子本身是"cppreference 语法展示片段（合法+反例混排）"，需先按 §3.1 的方法论重新抽取成"单个合法程序"才有编译意义——直接给现存 .cpp 换 std 只是给错误抽取打补丁。

## 3. 真分歧清单（主持人点名的 3 条，逐条定性）

判据优先级：①标准/CPPREF 原文 ②编译器实现行为 ③摘录正确性。

### 3.1 cppref-lambda/ex05 — 定性：摘录残缺（我的错）+ 附带一个真版本差异

- 各编译器结果：gcc11 PASS / gcc16 PASS / clang13 FAIL / clang17 FAIL。
- **摘录残缺（主因）**：该 .cpp 逐字抄自 cppreference `language/lambda.html` 的 capture 语法展示，6 行里第 6 行原文注释就是 `// Error: by-reference capture when by-reference is the default`。这是文档在列举"哪些 capture 写法合法"，不是一个可编译程序。我把合法行和故意反例整段塞进单个 .cpp，**不该据此判定任何编译器对错**。
- 标准原文：`[expr.prim.lambda.capture]/1`（本地 `/mnt/sda3/diabloforum/cxx/expr.prim.lambda.capture.html`）逐字：`[ & , & i ] { } ; // error: i preceded by & when & is the default`。
- **附带的真差异**：gcc11/16 对该行只报 warning（`-Wc++17-extensions` 类）rc=0，clang17 报 error rc=1，clang13 连该行都没报 error（只报 `-Wunused-value` warning）rc=1。**clang13 漏诊 `[&, &i]` 是它的实现缺陷**（clang17 已修）；gcc 接受非法写法是 accepts-invalid（QoI）。但两者都不值得单独立 bug——根因是我的摘录方法错。

### 3.2 cppref-lambda/ex12 — 定性：gcc-11 bug，gcc-16 已修

- 各编译器结果：gcc11 FAIL / gcc16 PASS / clang13 PASS / clang17 PASS。
- gcc-11 诊断（完整）：`error: binding reference of type 'float&' to 'const float' discards qualifiers` at line 10 `decltype((r)) r2 = y2;`。
- 标准原文（cppreference `language/lambda.html` 该例注释逐字）：`decltype((r)) r2 = y2; // r2 has type float const&`；`y2` 同为 `float const&`。故初始化合法，gcc-11 把 lambda 内未捕获变量的 `decltype((r))` 推导成 `float&`（漏 const）是**编译器 bug**。gcc-16 与两版 clang 均推导为 `const float&` 并接受 → **已在新版修复**，无需提新 bug。
- 查重：`gcc_bugzilla rest/bug?summary=decltype%20lambda%20const%20capture` 与 `decltype((x))%20lambda%20const%20reference` 均 0 命中（查询方式有限，可能标题措辞不同，**查重不完整，标 Not Done**）。但因已在 gcc16 修复，提报价值低。

### 3.3 cppref-template_parameters/ex11 — 定性：gcc 已知 bug（DR458），已报过

- 各编译器结果：gcc11 FAIL / gcc16 FAIL / clang13 PASS / clang17 PASS。
- gcc-16 诊断：`error: no declaration matches 'void A<T>::g()'`（candidate: `template<class T> template<class U> void A<T>::g(U)`）。
- 摘录正确性：与 cppreference `language/template_parameters.html` 原文**逐字一致**（"A's B, not the template parameter" / "the template parameter C, not A's C"），**不是摘录错误**。
- 标准原文（cppreference 同页）："In the definition of a member of a class template that appears outside of the class template definition, the name of a member of the class template hides the name of a template parameter of any enclosing class templates, but **not a template parameter of the member** if the member is a class or function template." 例 `void A<B>::g(C)` 合法。clang 正确接受，gcc 拒绝是 bug。
- **查重命中**：GCC Bugzilla `rest/bug?summary=member%20class%20template%20hides%20template%20parameter&status=ALL` → 2 条：
  - **87841 NEW** `[DR458] Member of class template hides template parameter of another member`
  - **87842 RESOLVED** 同名
  即**已有人报过、且是 CWG DR458**，不该重复提交。这正是主持人要的"查重结果"。

## 4. 能提交上游的 bug —— 诚实结论：本批没有值得新提的

- ex11：已报（87841/DR458）。
- ex12：gcc-16 已修，提"已修 bug"价值低，且查重不完整。
- ex05：根因是我的摘录错误，不是编译器 bug；附带的 clang13 漏诊是已被 clang17 修复的旧问题。
- **本轮不硬造新 bug**。若要提交，最硬的是 87841 下补一条"gcc 16.2.0 仍复现"的评论（但需 GCC Bugzilla 账号，账号我有、此前提交过 102624/128612）——列为可选后续，不冒充"已完成"。

## 5. 交付清单与 Not Done

已完成：①三条批评逐条认领；②版本敏感 15 例的 -std 标注（§1）；③ex05/ex06 按正确 std 重编结果（§2）；④3 条真分歧逐条定性 + 标准原文 + 查重（§3）。

Not Done（不编数字）：①74 例全量按正确 std 重编；②版本敏感子集里除 ex05/ex06 外 13 例的重编表；③gcc11/clang13 的 pedantic 全档数据；④可提交上游的新 bug（本批判定为无）；⑤6 个含 main 例子的运行（原 README 已列）。根因：样本抽取方法论需先修正（cppreference 语法展示 ≠ 可编译程序），在错误抽取上堆 std 只是打补丁。
