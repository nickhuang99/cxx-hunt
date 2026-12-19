<!-- doc-class: normative -->
# 12-20 笔记 03：cppref 第二轮 5 例（凑满今日 10 例）—— 提交成功 + 8 编译器实测

时间：2026-12-20 04:15–04:35 CST（UTC 2026-12-19 19:48–19:50Z）

## 一、提交状态（action=query 回读验证，user=Nickhuang99）

| # | 页面 | 提交前 live 空白 | 提交 revid | 时间(UTC) | URL |
|---|---|---|---|---|---|
| 6 | cpp/error/terminate_handler | `{{example}}` 空占位 | **192255** | 19:48:43Z | https://en.cppreference.com/w/cpp/error/terminate_handler |
| 7 | cpp/coroutine/suspend_never | `{{example}}` 空占位 | **192256** | 19:48:50Z | https://en.cppreference.com/w/cpp/coroutine/suspend_never |
| 8 | cpp/atomic/atomic_flag_test | `{{example}}` 空占位 | **192257** | 19:48:56Z | https://en.cppreference.com/w/cpp/atomic/atomic_flag_test |
| 9 | cpp/atomic/atomic_wait | `{{example}}` 空占位 | **192258** | 19:49:03Z | https://en.cppreference.com/w/cpp/atomic/atomic_wait |
| 10 | cpp/filesystem/is_other | `{{example}}` 空占位 | **192259** | 19:50:18Z | https://en.cppreference.com/w/cpp/filesystem/is_other |

- 第 9→10 例首投 ratelimited（8 edits/60s），等 45s 后重投成功。
- 提交后回读：10/10 例（含第一轮 5 例）文本含 `|code=` 与 `|output=` 且非空（见 `evidence/cppref-revids-2026-12-20-all10.json`）。
- 不复用今日第一轮 5 例、也不再复 12-19 的 7 例。

## 二、8 编译器实测（-std=c++20 -fsyntax-only，5 例 × 8 = 40 格）

文件：`evidence/cppref-new-examples-2026-12-20-matrix-batch2.tsv`

- 39/40 rc=0；**1 格 rc=1 = suspend_never × clang13.0.1**，与 suspend_always 同类**环境互斥**：libstdc++-11 `<coroutine>` 需 `__cpp_impl_coroutine`，clang13 不定义（只 `__cpp_coroutines`）；按 PM 提醒不改例子迎合，照 suspend_always 先例在 README 写清。
- 运行验证（GCC 16.2.0，`-std=c++20 -pthread`，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）5 例全编译+运行 rc=0，输出为 `|output=` 各行：
  - terminate_handler: `installed as expected: 1`
  - suspend_never: `before / coroutine body ran eagerly / after`
  - atomic_flag_test: `initial: 0 / test_and_set returned: 0 / after set: 1`
  - atomic_wait: `waiting... / value = 42`
  - is_other: `regular file: 0 / directory:    0 / fifo:         1 / not_found:    0`

## 三、本轮 10 例总计（今日 12-20）
- 第一轮 5 例：192250–192254（见 01 报告）
- 第二轮 5 例：192255–192259（本报告）
- 合计 **10 个新页、10 个 revid、80 格编译实测（78 rc=0 + 2 格 clang13 coroutine 环境互斥）**
