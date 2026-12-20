<!-- doc-class: normative -->
# 12-21 笔记 04（修订版 v2）：C++23 库特性例 std::inout_ptr_t —— 已提交；矩阵按「同等标准库基线」重测（修正 v1 的配置口径）

修订时间：2026-12-20 20:40 CST ｜ 修订原因：操作员读 v1 指出「Clang 全失败」是测试配置问题（默认链系统 libstdc++-11，无 `<bits/out_ptr.h>`），不是编译器不支持；要求按同等标准库基线重跑。

## 一、提交（不变）
- 页面：**cpp/memory/inout_ptr_t**（C++23，`<memory>`，P1132R8）
- 提交前 `?action=raw` 实测 live 只有 `{{example}}` 空占位（oldid 184493，5,137 B）
- 提交成功 **revid 192310**（2026-12-20T07:51:25Z，user=Nickhuang99，回读 `|code=`/`|output=` 非空）
- URL https://en.cppreference.com/w/cpp/memory/inout_ptr_t (oldid 192310)

## 二、纠正 v1 的结论口径（重要）
- ❌ v1 写「Clang 17/22/23 等 rc=1 —— 库不支持 → 不是 clang 缺陷」，容易被读成 clang 不支持 C++23 inout_ptr。
- ✅ 正确事实：v1 运行 clang 时**未指向新版标准库**，clang 默认链系统 `/usr/include/c++/11`（libstdc++-11 没有 `inout_ptr`），所以报 `no member named 'inout_ptr' in namespace 'std'`。这是**标准库版本配置问题**，不是 clang 语法/实现问题。
- 复算证据：同一份 `inout_ptr_example.cpp`，同一 clang 17.0.6 二进制，加 `--gcc-toolchain=/mnt/sda1/gccdev/gccs-install/14.4.0` 后 **rc=0**，且全链编译+运行 rc=0，输出正是 `old age: 20` / `rc=0 name=bob age=30`。

## 三、重跑矩阵：每编译器用同等标准库基线（`evidence/inout_ptr_example_cxx23-matrix.tsv`，含 flags 列）

| 编译器 | flags | 标准库基线 | rc | 说明 |
|---|---|---|---|---|
| GCC 11.4.0 | `-std=c++23` | libstdc++-11（自带） | 1 | 该库无 `inout_ptr`（C++23 库特性在 GCC 11 libstdc++ 中未提供） |
| GCC 14.4.0 | `-std=c++23` | libstdc++-14（自带） | **0** | |
| GCC 15.3.0 | `-std=c++23` | libstdc++-15（自带） | **0** | |
| GCC 16.2.0 | `-std=c++23` | libstdc++-16（自带） | **0** | 编译+运行 rc=0 |
| Clang 13.0.1 | `-std=c++2b --gcc-toolchain=…/14.4.0` | libstdc++-14 | 134 | 断言崩溃 `FoldingSet.h: Node already inserted!`（见下） |
| Clang 14.0.6 | `-std=c++2b --gcc-toolchain=…/14.4.0` | libstdc++-14 | 134 | 同上断言崩溃 |
| Clang 15.0.7 | `-std=c++2b --gcc-toolchain=…/14.4.0` | libstdc++-14 | 1 | 先 6 个 error 解析 libstdc++-14 `iterator_concepts.h:1058` 的 `__begin`，之后也触发同一断言（其断言非致命退出，rc=1） |
| Clang 16.0.6 | `-std=c++2b --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | |
| Clang 17.0.6 | `-std=c++23 --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | 编译+运行 rc=0 |
| Clang 20.1.8 | `-std=c++23 --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | |
| Clang 21.1.8 | `-std=c++23 --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | |
| Clang 22.1.8 | `-std=c++23 --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | |
| Clang 23.1.7 | `-std=c++23 --gcc-toolchain=…/14.4.0` | libstdc++-14 | **0** | |

**结论一行**：GCC 14/15/16、Clang 16/17/20/21/22/23 在同等 C++23 标准库（libstdc++-14+）下 **rc=0**；Clang 13/14 断言崩溃（真实编译器缺陷，另立备注，见四）；Clang 15 对 libstdc++-14 头解析失败并触发同一断言；GCC 11 的 libstdc++ 无 C++23 `inout_ptr`（库版本，不是编译器不支持）。

## 四、Clang 13/14 的断言崩溃（最小复现，是否提 issue 待 PM 定）
- 最小用例：`evidence/inout_ptr_clang_assert_min.cpp`（10 行：`#include <memory>` + `<string>` + `std::unique_ptr` + `std::inout_ptr(p)` 传给 C 风格 `T**` 函数）
- 实测（均加 `--gcc-toolchain=/mnt/sda1/gccdev/gccs-install/14.4.0`，libstdc++-14；clang-15.0.7 的 asserts 构建 `LLVM_ENABLE_ASSERTIONS=ON`）：
  - clang 13.0.1 / 14.0.6：**rc=134**，`llvm/ADT/FoldingSet.h:479/480 Assertion 'Inserted == N && "Node already inserted!"' failed`（`ContextualFoldingSet<clang::ConstraintSatisfaction>`）
  - clang 15.0.7：同上断言被触发（rc=1，其断言路径非 abort）
  - clang 16.0.6 起 rc=0
  - GCC 16.2.0 同文件 `-std=c++23` rc=0（非库/用法问题）
- 查重：GitHub 检索 `"Node already inserted" ConstraintSatisfaction` / `FoldingSet "Inserted == N"` / `"already inserted" inout_ptr` 命中 3 条相近旧 issue（50891/53213/45736，2020–2022，均已 closed，且非 inout_ptr 场景），无对应 issue。
- **我的判断**：是真实的 clang 13/14/15 编译器断言崩溃（约束满足缓存插入重复节点），但它只在旧版 + 新版 libstdc++ 组合下触发（16 起不崩），属于「已由新版本修复的历史缺陷」。价值较低、且上游会归类为 fixed-by-16；建议**暂不提交**，只作为 finding 记录（如果您要提，可当「验证旧版已修」的封案评论，不占新 issue）。按您指示先不提交上游，等您看过再定。

## 五、例子的 wiki 文本（未改措辞）
页面正文和例子注释里没有任何「Clang 不支持」的措辞（提交文本只有 `// Requirement: C++23 <memory>` 与代码、输出），无需改。
