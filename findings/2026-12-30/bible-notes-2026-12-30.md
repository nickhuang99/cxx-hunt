# bible-notes 2026-12-30 — LLVM 三 stage bootstrap 的官方机制 + 今日两个真坑（L1/L2/L3）

## L1｜官方文档精读（≥20 页）
- LLVM AdvancedBuilds.html：`CLANG_ENABLE_BOOTSTRAP`（stage1 用 host 编译器编 clang，stage2 用 stage1 clang 编 clang；官方称 "two-stage bootstrap"，配置示例 `-DCLANG_ENABLE_BOOTSTRAP=On -DCLANG_BOOTSTRAP_PASSTHROUGH=...`）
- LLVM GettingStarted.html：Options you can use to configure the build（LLVM_ENABLE_ASSERTIONS / CMAKE_BUILD_TYPE / LLVM_ENABLE_PROJECTS / LLVM_ENABLE_RUNTIMES / LLVM_BUILD_TESTS / LLVM_INCLUDE_TESTS / LLVM_PARALLEL_LINK_JOBS / LLVM_USE_LINKER / LLVM_LOCAL_RPATH / CLANG_DEFAULT_CXX_STDLIB）
- LLVM CMake.html：LLVM_ENABLE_RUNTIMES 与 LLVM_ENABLE_PROJECTS 的区别（projects 用 host 编译器编；runtimes 放在 runtimes/ 子构建、用刚编出的工具链编）
- LLVM TestingGuide.html：check-all = 全部 in-tree 回归（lit）+ unit（gtest，须 LLVM_BUILD_TESTS=ON）
- LLVM libunwind 源码 `libunwind/src/CMakeLists.txt:95` 的报错原文（今日实测触发）
- C++ 标准 [temp.expl.spec]/4（显式特化须有可达主模板；`template<> class X<int>{};` → X not a template）
- C++ 标准 [expr.prim.lambda.closure]/1（闭包类型是 class type，不可命名）

## L2｜cppreference 条目（10 条）
1. `cpp/language/template_specialization`（显式特化）
2. `cpp/language/lambda`（闭包类型）
3. `cpp/language/decltype`（lambda 可进 decltype，P0315R4，C++20）
4. `cpp/compiler_support`（LLVM 23.1.7 / GCC 16.2）
5. `cpp/atomic/atomic/wait` 与 `cpp/atomic/atomic/notify_one`（今天查看空白候选页学到：它们是 include-page 模板共享，模板页 Template:cpp/atomic/atomic/wait 已有 example 191466）
6. `cpp/container/flat_map` 系列（include-page 共享：cpp/container/count_ord 模板 192764 有 example）
7. `cpp/container/map/count`（走 include-page → Template 已有 example）
8. `cpp/chrono/clock_cast`（revid 193133）
9. `cpp/chrono/month_weekday_last/formatter`（revid 193139）
10. `cpp/types/is_same`（同一实例闭包类型）

## L3｜今日 bug 判定（bootstrap 两坑，三层判据）
主题：Clang 23.1.7 stage1 首次 build 的两个失败点
- 层 1 标准/文档明确：LLVM_ENABLE_RUNTIMES 必须「用**刚编好的**工具链」构建（CMake.html 明说 runtimes 是独立项目构建）；stage1 阶段用的是 host gcc-11，此时用 same-tree runtimes 子配置会出错（实测 libunwind/src/CMakeLists.txt:95「Compiler doesn't support generation of unwind tables if exception support is disabled…」+ 同批 try_compile 多项 Failed）。
- 层 2 文档空白：文档没写「同一份 cmake invocation 里同时指定 ENABLE_PROJECTS 与 ENABLE_RUNTIMES 时 runtimes 子配置如何继承 C flags」。
- 层 3 实测自相矛盾（证据）：同一 configure + 仅去 runtimes → BUILD_RC=0；仅去 CLANG_DEFAULT_RTLIB=compiler-rt 后 stage1 clang 才能链接（此前 link 时报 `libclang_rt.builtins.a: No such file or directory`）。→ 结论是「配置共存问题」，不是缺陷；按文档把 runtimes 拆到独立 build 目录。
- 我的处置：stage1 只编 clang 本体（RUNTIMES=""、RTLIB 留空）→ 通过；libcxx/libcxxabi/libunwind 用 stage1 clang 在独立 build/runtimes 编（自闭环）；stage2 用 stage1 clang 编 clang 本体（在跑）。

## 附：方法教训（今日）
- 「同一份 configure 全塞进一个 invocation」会让 `LLVM_ENABLE_RUNTIMES` 与 `-DCLANG_DEFAULT_RTLIB=compiler-rt` 互相绊：runtimes 子 configure 的 try_compile 全 Failed；`CLANG_DEFAULT_RTLIB=compiler-rt` 又让刚编的 clang 默认去链接尚未构建的 `libclang_rt.builtins.a`。
- 修正法：stage1 去掉 runtimes 和 RTLIB 默认值 → 通过（实测两坑都真）。
