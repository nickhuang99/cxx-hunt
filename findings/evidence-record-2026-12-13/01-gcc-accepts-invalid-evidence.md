<!-- doc-class: normative -->
# 实测记录（evidence record）：4 条 GCC accepts-invalid 报告的本机编译结果 + 逐字 ISO 条文

> 措辞边界（操作员硬规则 2026-12-13）：本文件**不判定任何 bug 成立与否**——认定权只属于 GCC/LLVM 官方管理员。本文只做两件事：①陈述本机真实编译结果；②逐字引用 ISO working draft 条文；③如实抄录上游报告状态。凡"上游说的"和"我测到的"分栏，不混写。

## 一、实测结果（本人本机真实运行，非推断）

测试条件统一：`-std=c++17 -pedantic-errors -fsyntax-only`；clang 显式加 GCC11 头路径 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`（防止找不到标准库的假阴性）。四编译器：gcc-11.4.0（`/usr/bin/g++-11`）、gcc-16.2.0（`/mnt/sda1/gccdev/install/bin/g++`）、clang-13.0.1（`/usr/local/bin/clang-13`）、clang-17.0.6（`/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++`）。逐格数据见 `examples.tsv`，最小源码见 `examples/`。

| 用例 | gcc-11.4.0 | gcc-16.2.0 | clang-13.0.1 | clang-17.0.6 |
|---|---|---|---|---|
| #128323 | rc=0（接受） | rc=0（接受） | rc=1（拒绝：`static const volatile data member must be initialized out of line`） | rc=1（同上） |
| #128317 | rc=0（接受） | rc=0（接受） | rc=1（`cannot initialize non-class type 'int' with a parenthesized initializer`） | rc=1（同上） |
| #121267 | rc=0（接受） | rc=0（接受） | rc=1（`initializer-string for char array is too long`） | rc=1（同，附 `array size is 1 but initializer-string is 5`） |
| #128321（对照） | rc=0（接受） | rc=1（`variable or field 'f' declared void`） | rc=1（`expected expression`） | rc=1（同上） |
| #123305（对照） | rc=1（`zero-size array 't'`） | rc=1（同上） | rc=1（`-Werror,-Wzero-length-array`） | rc=1（同上） |
| #122738（对照） | rc=1（`'_Atomic' does not name a type`） | rc=1（`expected unqualified-id before 'int'`） | rc=1（`declaration of anonymous struct must be a definition`） | rc=1（同上） |
| #123030（对照） | rc=0（接受） | rc=1（`use of deleted function 'Y::~Y()'`） | rc=1（`attempt to use a deleted function`） | rc=1（同上） |

以上仅为"本机实测结果"陈述，不含任何"哪个编译器错"的结论。

## 二、逐字 ISO working draft 条文（本人 curl `https://eel.is/c++draft/<clause>` HTTP 200 摘录）

- **#128323 相关** — `[class.static.data]/4`："If a **non-volatile** non-inline const static data member is of integral or enumeration type, its declaration in the class definition can specify a brace-or-equal-initializer in which every initializer-clause that is an assignment-expression is a constant expression."
- **#128317 相关** — `[dcl.init.general]/12`："If the entity being initialized does not have class or array type, the expression-list in a parenthesized initializer **shall be a single expression**."
- **#121267 相关** — `[temp.deduct.call]/1`："If removing references and cv-qualifiers from P gives ... `P′[N]` ... and the argument is a non-empty initializer list, then deduction is instead performed **as if each element of the initializer list were the argument for a separate parameter** having type P′."（clang-17 诊断中 "array size is 1" 与此读法一致）

条文引用只是原文陈述，是否适用于具体用例、谁对谁错，留给管理员与 CWG。

## 三、上游报告状态（本人 curl GCC Bugzilla REST 实取，抄录不改）

| ID | reporter | 创建日期 | 官方 status（本轮现 curl REST 抄录） | last_change_time | 本机观察（不改官方 status） |
|---|---|---|---|---|---|
| 128323 | `652023330028@smail.nju.edu.cn` | 2026-10-30 | **UNCONFIRMED** | 2026-10-31T15:49:33Z | 本机 rc=0/0/1/1（gcc 接受、clang 拒）；无 maintainer 评论 |
| 128317 | `652023330028@smail.nju.edu.cn` | 2026-10-30 | **UNCONFIRMED** | 2026-10-31T00:50:16Z | 本机 rc=0/0/1/1；无 maintainer 评论 |
| 121267 | `janschultke@googlemail.com` | 2025-07-28 | **UNCONFIRMED** | 2025-07-29T11:54:48Z | 本机 rc=0/0/1/1；8 条评论有 maintainer pinskia 异议（3/4 接受）→ 本机观察为争议，但不改官方 status |
| 128321 | `652023330028@smail.nju.edu.cn` | 2026-10-30 | **UNCONFIRMED** | 2026-10-31T15:49:01Z | 本机 gcc11=0/gcc16=1（未测 trunk）；"trunk 17 回归"是 reporter 陈述 |
| 123305 | 上游 reporter | 2025-12-26 | **UNCONFIRMED** | 2025-12-26T21:07:48Z | 本机四编译器全 rc=1（全拒） |
| 122738 | `janschultke@googlemail.com` | 2025-11-18 | **NEW**（官方 2026-06-20 确认） | 2026-06-20T13:02:50Z | 本机四家全 rc=1、未复现 reporter 所述——**这是本机观察，不覆盖官方 NEW** |
| 123030 | `richard-gccbugzilla@metafoo.co.uk` | 2025-12-06 | **ASSIGNED**（官方 2026-11-09 接手） | 2026-11-09T07:37:37Z | 本机 gcc11=0、gcc16=1、clang 全拒——**这是本机观察，不覆盖官方 ASSIGNED** |
| 87841（本批之外，历史引用） | — | — | **NEW** | 2026-12-11T11:24:11Z | 官方已确认的历史 bug（DR458），仅作引用，不计入本批 7 条 |

**两列分离原则**：左列「官方 status」原样抄 REST 返回值（本轮 2026-12-13 现 curl，不沿用旧值）；右列「本机观察」是我方实测与判断，**谁也不覆盖谁**。此前我把"本机不复现/本机已修"误当成可把 122738/123030 从官方已确认里划走的理由，是错的——已纠正。

## 四、口径（以官方状态为准）

```
实测记录 7 条（examples.tsv 7 个用例）
其中官方已确认(NEW 或 ASSIGNED) = 2（#122738 NEW、#123030 ASSIGNED）
上游 UNCONFIRMED = 5（128323、128317、121267、128321、123305）
另引用官方已确认历史 bug = 1（#87841 NEW，本批之外）
```
状态全部来自本轮 2026-12-13 现 curl REST，不沿用上一版。
"本机复现，上游 UNCONFIRMED，官方未认定"是对 128323/128317 的准确描述——本记录通篇只陈述实测数据与条文原文，不使用任何"成立/错误"结论性措辞。

## 五、我能做与不能做（操作员硬规则）

- 能做：给上游报告加 comment，条件是提供可跑的复现代码 + 实际编译输出（真凭实据），不替管理员下结论。大家更看重实际编译器运行结果，不是论证逻辑。
- 能做：指出对方报告的技术事实问题（如"引的条文不是这一条"），但**不下"所以 bug 不成立"的结论**。
- 不做：替管理员认定"这是 gcc 的 bug"；不使用任何"证明/判定成立"式结论措辞。
- 边际价值：别人没测过的实测数据，不是重复推导别人能预测的东西。

## 六、边界与 Not Done

- 只 `-fsyntax-only`，未测运行时行为（本记录结论不依赖运行）。
- 未测更多 GCC/clang 版本；未测 trunk（128321 的 trunk 说法是上游陈述）。
- 未向上游提交任何 comment 或新 issue（账号/措辞是操作员决策）。
