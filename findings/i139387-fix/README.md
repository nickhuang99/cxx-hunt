<!-- doc-class: normative -->
# 亲自修复 LLVM #139387：从分析到补丁到验证

操作员指令（2026-12-14）：光分析没用——"没有自己去实际修改代码去验证等于空"，要亲自改代码 fix bug，做出可见成就。本文记录全过程。

## 一、Bug 与目标

- 上游：https://github.com/llvm/llvm-project/issues/139387#issuecomment-7533173000 （我的评论，指出 17.0.1 只修了一条路径、另一条路径版本范围相反）
- 崩溃复现（Reproducer A，无外部依赖）：
```cpp
template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(decltype([]{return 0;}) t){}
```
- 红基线（本机源码构建 clang 16.0.6）：`rc=1` + "PLEASE submit a bug report..."，gdb 栈 `TemplateName::getKind()` ← `ASTContext::getNameForTemplate()` ← `Sema::GetNameFromUnqualifiedId()` ← `HandleDeclarator()` ← `ActOnStartOfFunctionDef()` —— 与 issue 原始栈一致。

## 二、根因（源码 + gdb + 版本对比三重锁定）

1. `clang/lib/Sema/SemaDecl.cpp:5916-5920`（clang-16 源码）`GetNameFromUnqualifiedId` 的 `IK_TemplateId` 分支：
```cpp
TemplateName TName = Name.TemplateId->Template.get();
return Context.getNameForTemplate(TName, TNameLoc);   // 无空值检查
```
2. `clang/lib/AST/ASTContext.cpp:6166` `getNameForTemplate` 第一行就 `switch (Name.getKind())`；`TemplateName::isNull()` 存在，但此处未检查 → 空 Storage 被 `getKind()` 解引用 → SIGSEGV。
3. 同函数其它 case（如 `IK_DestructorName`）在 `Ty.isNull()` 时返回空 `DeclarationNameInfo()`；`IK_TemplateId` 少了这层防护。
4. 版本对比：clang-17/23 这段源码**逐字未变**，但 17 起 Reproducer A 不再崩（报 "no function template matches"）——说明上游是从更上层（填充 TemplateId->Template 处）规避了空值；本补丁在消费端加防护，是独立且最小的止血点。

## 三、补丁（实际应用到 clang-16 源码树）

文件：`/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src/clang/lib/Sema/SemaDecl.cpp`
备份：`SemaDecl.cpp.pre-i139387-fix.bak`（原文件 sha256 `70412427af20a639ef33261249ff7f08fa9807948f0fdbe1625d08666b7444e7`）
改动（+7 行）：在 `IK_TemplateId` case 的 `getNameForTemplate` 调用前加：
```cpp
if (TName.isNull())
  return DeclarationNameInfo();
```
设计理由：与同函数其它失败分支一致地返回空名，让上层走正常诊断路径（"no function template matches"），不改变任何非空 TemplateName 的行为。

## 四、验证计划（红绿 + 对照组）

编译：`cd /mnt/sda1/gccdev/clangdev/build/clang-16.0.6 && ninja -j2 clang`（增量，改一个 .cpp + 链接）
验证命令（统一 `-std=c++20 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -fsyntax-only`）：
- 绿1：repro-a.cpp 不再 SIGSEGV（无 "PLEASE submit a bug report"），给正常诊断。
- 对照1：control-valid-specialization.cpp（`g<int>` 正常特化）rc=0，行为不变。
- 对照2：control-member-specialization.cpp（`S::m<int>` 成员特化）rc=0，行为不变。
- 回归：与未打补丁的 clang-16（原二进制备份）逐用例对比，确认补丁只改变崩溃用例。

（编译与实测结果待填入第五节。）

## 五、实测结果（全部本轮真跑，2026-12-14）

编译：`ninja -j2 clang` → `[4/4] Creating executable symlink bin/clang`，exit 0（63.8s；仅 SemaDecl.cpp 的既有 visibility 警告，无新错误）。

红绿对比（同一 repro/对照组，红=未打补丁的 install 版 clang-16，绿=打补丁的 build 版 clang-16）：

| 用例 | 红（原版） | 绿（补丁版） |
|---|---|---|
| repro-a.cpp（崩溃复现） | rc=1 + **"PLEASE submit a bug report..."**（SIGSEGV） | rc=1 + `error: declarator requires an identifier`（**正常诊断，无崩溃**；"PLEASE submit" 计数=0） |
| control-valid-specialization.cpp | rc=0 | rc=0（不变） |
| control-member-specialization.cpp | rc=0 | rc=0（不变） |

- **核心成就**：SIGSEGV → 正常诊断，且合法特化零回归。
- 诊断措辞与 clang-17（上游已修该路径）不同：补丁版是 "declarator requires an identifier"，clang17 是 "no function template matches"。因 `GetNameFromUnqualifiedId` 返回空名后上层走了不同分支——不影响"不崩 + 有诊断"的目标，如实记录差异。
- 回归：官方 lit SemaCXX 子集 3/3 PASS（template-specialization.cpp / template-specialization-fatal.cpp / invalid-template-specifier.cpp，exit 0）。

**诚实边界**：issue 原始报告的"构造函数 + delegate"路径，我手写的 delegate 简化定义在 clang16/17 上均只报普通类型错误、未能触发原始崩溃（编译器探索器的 delegate 定义语义不同），故该路径**未被本补丁验证覆盖**；本补丁确证修复的是 Reproducer A（顶层函数模板显式特化）路径。

## 六、patch 状态与上游

- 补丁只改本地源码树 `/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src/`，未提交任何 upstream PR/评论——按操作员谨慎纪律，发 upstream 前需逐字复核并经操作员授权（用其账号、人类身份）。
- 备份 `SemaDecl.cpp.pre-i139387-fix.bak` 保留，可随时还原。
- 这是"可见成就"的第一步：本地真实改码 → 重新编译 → 红绿验证 → 回归测试，全程可重算。
