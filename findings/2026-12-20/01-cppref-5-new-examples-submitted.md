<!-- doc-class: normative -->
# 12-20 笔记 01：cppreference 新 5 例（都是原为空 example 的页）—— 8 编译器实测 + 全部提交成功

时间：2026-12-20 03:40–04:00 CST（UTC 2026-12-19 19:40–19:41Z）

## 一、5 例提交状态（action=query 回读验证，user=Nickhuang99 autoconfirmed）

| # | 页面 | 空白核实（live `?action=raw`） | 提交 revid | 时间(UTC) | 页面 URL |
|---|---|---|---|---|---|
| 1 | cpp/error/make_exception_ptr | `{{example}}` 空占位 | **192250** | 2026-12-19T19:40:29Z | https://en.cppreference.com/w/cpp/error/make_exception_ptr |
| 2 | cpp/memory/assume_aligned | `{{example}}` 空占位 | **192251** | 19:40:36Z | https://en.cppreference.com/w/cpp/memory/assume_aligned |
| 3 | cpp/coroutine/suspend_always | `{{example}}` 空占位 | **192252** | 19:40:42Z | https://en.cppreference.com/w/cpp/coroutine/suspend_always |
| 4 | cpp/iterator/move_sentinel | `{{example}}` 空占位 | **192253** | 19:40:49Z | https://en.cppreference.com/w/cpp/iterator/move_sentinel |
| 5 | cpp/error/get_terminate | `{{example}}` 空占位 | **192254** | 19:41:51Z | https://en.cppreference.com/w/cpp/error/get_terminate |

- 提交前逐页 `?action=raw` 实测 live 文本里 `{{example}}` 为空占位（非本地镜像推断）；提交后再次 `action=query&prop=revisions&rvprop=ids|timestamp|user|content` 回读，5/5 文本含 `|code=` 与 `|output=` 且非空。
- 第 5 例首投遇 `ratelimited`（8 edits/60s 限速），等 45s 后重投成功。
- 每例的「设计目的」写在代码首部注释（例：make_exception_ptr=把异常对象存成 exception_ptr 以便稍后重抛；assume_aligned=把对齐假设告诉优化器、必须经返回值访问；suspend_always=生成器式协程的挂起点；move_sentinel=给 move_iterator 配 sentinel；get_terminate=读/恢复已安装的 terminate handler）。
- **例子代码本体**不含「cppreference 草稿注释」——提交的 wikitext 已剥去 draft 头部注释（只留 `#include`/`int main`）。

## 二、8 编译器实测（-std=c++20 -fsyntax-only）

文件：`evidence/cppref-new-examples-2026-12-20-matrix.tsv`（5 例 × 8 编译器 = 40 格）

- 39/40 rc=0；**1 格 rc=1 = suspend_always × clang13.0.1**，根因是 **环境互斥**：libstdc++-11 的 `<coroutine>` 守卫 `#if __cpp_impl_coroutine`，而 clang13.0.1 只定义 `__cpp_coroutines`（TS）不定义 `__cpp_impl_coroutine`（`-dM -E` 实测 clang13=0 / clang17=201902L）；`-fcoroutines`（clang13 报 unknown argument）、`-fcoroutines-ts`、`-std=c++2b` 均无效。同文件在 clang17/22/23 与 GCC 11/14/15/16 全 rc=0。详见 `evidence/README-matrix-note.md`。
- clang 列统一加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11`（本机无 libstdc++-12 头，不加会假失败）。
- 运行验证：GCC 16.2.0（`-std=c++20`，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）5 例全编译+运行 rc=0，输出即 `|output=` 行。

## 三、复算命令

```
# 1) 看矩阵
cat /home/nick/diabloforum/study/2026-12-20/evidence/cppref-new-examples-2026-12-20-matrix.tsv
# 2) 看 live revid（任一例）
curl -sS 'https://en.cppreference.com/api.php?action=query&prop=revisions&titles=cpp/error/get_terminate&rvprop=ids|timestamp|user&format=json'
# 3) 本地复跑 5 例（GCC 16.2）
G=/mnt/sda1/gccdev/install/bin/g++; export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
for f in make_exception_ptr assume_aligned suspend_always move_sentinel get_terminate; do
  $G -std=c++20 -o /tmp/$f /home/nick/diabloforum/study/2026-12-20/evidence/${f}_example.cpp && /tmp/$f; echo rc=$?
done
```

## Not Done（诚实）
- bug 线（#254375 新回复/新候选）另见 02 报告；本文件仅覆盖 cppref 5 例。
