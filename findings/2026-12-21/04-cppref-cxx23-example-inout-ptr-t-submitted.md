<!-- doc-class: normative -->
# 12-21 笔记 04：补 C++23 库特性例（PM 对账 12-20 未达标子项）—— std::inout_ptr_t 已提交

时间：2026-12-20 15:58–16:00 CST（UTC 2026-12-20 07:51:25Z）
提交：https://en.cppreference.com/w/cpp/memory/inout_ptr_t (oldid **192310**，user=Nickhuang99，回读 `|code=`/`|output=` 非空)

## 一、任务来源
PM 15:58 对账：12-20 的 00-plan 写「cppref 新页 ≥5 例，至少 1 例 C++23 库特性」，交的 10 例（192250–192259）全是 C++11/17/20 → 该子项未达标，要求本批补 1 例 C++23 库特性新页。

## 二、为什么选 std::inout_ptr_t（P1132R8，C++23 <memory>）
- 先 `?action=raw` 实测 live 文本只有 `{{example}}` 空占位（184493，5,137 B）。
- 选它因为**设计目的清楚**：把 smart pointer 适配成 C 风格 API 的 `T**`，进入时给外部函数读旧值、返回时按被写回的新指针 reset 智能指针 —— 可演示「读旧 + 写新」双向行为，不是语法糖。
- 例子：`C_api(Person**, name, age)` 读到旧 age=20 并替换成 bob/30；无内存泄漏、无 UB，输出两行。

## 三、8 编译器矩阵（-std=c++23 -fsyntax-only，`evidence/inout_ptr_example_cxx23-matrix.tsv`）
| 编译器 | rc | 备注 |
|---|---|---|
| GCC 14.4.0 / 15.3.0 / 16.2.0 | **0** | 三版 libstdc++ 均有 `<bits/out_ptr.h>` |
| Clang 17.0.6 / 22.1.8 / 23.1.7 | **1** | `no member named 'inout_ptr' in namespace 'std'` — 它们链接 libstdc++-11 头（本机只有 /usr/include/c++/11），**库不支持**，不是编译器缺陷；如实记录 |
| GCC 11.4.0 | 1 | 老 libstdc++（11）无 C++23 inout_ptr |
| Clang 13.0.1 | 1 | 同上（借 /usr/include/c++/11） |
运行验证：GCC 16.2.0 `-std=c++23` 编译+运行 rc=0，输出 `old age: 20` / `rc=0 name=bob age=30`，即页面 `|output=` 两行。

## 四、今天 cppref 累计 = 6 例
- 第三批 5 例：192292 atomic_init / 192293 atomic_signal_fence / 192294 copy_symlink / 192295 directory_options / 192296 incrementable_traits（见 03-*）
- 补 C++23 1 例：**192310** inout_ptr_t（本文件）
