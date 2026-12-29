# bible-notes 2026-12-29 — 构建合规性 checklist（L1 标准/官方文档精读）+ L2 条目 + L3 bug 判定

## L1｜官方文档精读（≥20 页）
精读对象：LLVM 官方构建文档 + GCC install 文档 + C++ 标准 [temp.expl.spec] / [expr.prim.lambda.closure]。
- LLVM GettingStarted「Options you can use to configure the build」全表（LLVM_ENABLE_ASSERTIONS / CMAKE_BUILD_TYPE / LLVM_ENABLE_PROJECTS / LLVM_ENABLE_RUNTIMES / LLVM_BUILD_TESTS / LLVM_INCLUDE_TESTS / LLVM_PARALLEL_LINK_JOBS / LLVM_USE_LINKER / LLVM_LOCAL_RPATH / CLANG_DEFAULT_CXX_STDLIB / LLVM_TARGETS_TO_BUILD / BUILD_SHARED_LIBS）
- LLVM CMake.md（LLVM_BUILD_TESTS:407-413「Include LLVM unit tests in the 'all' build target. Defaults to OFF. Targets for building each unit test are generated in any case」）
- LLVM TestingGuide.md:105-140（check-all = unit+regression）、AdvancedBuilds.md:240-270（CLANG_ENABLE_BOOTSTRAP stage1→stage2）、DeveloperPolicy.md:200/:907（必须带回归测试；check-all must pass）、TestSuiteGuide.md（外部 llvm-test-suite）
- GCC install/configure 文档（--enable-bootstrap 默认、--disable-multilib、GMP/MPFR/MPC 指针、--with-system-zlib）
- 标准 [temp.expl.spec]/4（`template<> class X<int>{};` → error: X not a template）、[expr.prim.lambda.closure]/1（闭包类型）

## L2｜cppreference 条目（10 条）
1. `template_specialization`（显式特化语法与「必须可达的主模板」）
2. `lambda`（闭包类型与 [expr.prim.lambda.closure]）
3. `decltype`（C++20 起 lambda 可进 decltype，P0315R4）
4. `type_traits/is_same`（跨实例闭包类型）
5. `alias_template`（[temp.alias] 与 CWG 2794 空白）
6. `new_expression` / `delete_expression`（TemplateIdAnnotation 生命周期不属标准层）
7. `translation_unit`（诊断位置 / SourceLocation 非标准概念）
8. `compiler_support`（LLVM 23.1.7 vs GCC 16.2）
9. `template_parameters`（NTTP 默认实参与 #230513 场景）
10. `undefined_behavior`（UAF 属实现缺陷）

## L3｜bug 判定（今天唯一一条结论，3 层判据）
主题：clang 诊断位置错位（v4_probe.cpp 报错落在 iostream 随机行）
- 层 1 标准明确：程序本身非法（[temp.expl.spec]/4，GCC 16.2 报 `'f' is not a function template` 正确）；clang 也报错但位置随机。
- 层 2 标准空白：诊断位置（SourceLocation 的行列）不是标准内容，标准不规定 —— 错位本身不是「违反标准」。
- 层 3 实现自相矛盾（最强证据）：同输入 27/27 次报错位置各不相同（9 组环境×3 次，`/usr/lib/gcc/x86_64-linux-gnu/12/.../c++/12/iostream:17..21:N` 随机）；valgrind 实测 `Invalid read of size 8` 11 次，首条 `Sema::GetNameFromUnqualifiedId` ← `Parser::DestroyTemplateIds()`（Parser.cpp:587）→ 前端 use-after-free，非标准争议。
- 归属：#221102 / #77698（open）同族；#230513（merge 53191d4a39ea，2026-10-10）只修 NTTP 默认实参且不在 23.1.7（compare release/23.x behind 13533）。
- 环境无关：27 次含 env -i / bwrap / LC_ALL=C / CC_INC= / 两种 LD_LIBRARY_PATH / --gcc-toolchain / --gcc-install-dir 全随机。

## 附：长期习惯（PM 06:1x 采信）
功能性验证（能编/能跑/套件绿）≠ 合规性验证（逐条对官方清单）。
构建前抄官方必选/可选表 → 四列（我们的值|官方原文|合规否|偏差原因）；构建后 CMakeCache/config.log 逐键 diff。
本次 clang-23.1.7 四条偏差：CMAKE_CXX_COMPILER=clang-17.0.6、-isystem c++/11 + -L gcc/11、LLVM_ENABLE_RUNTIMES 空、LLVM_BUILD_TESTS=OFF+LLVM_PARALLEL_LINK_JOBS 空。
GCC 14.4.0 新树已合规（--enable-bootstrap 默认、无 -isystem c++/11）。
