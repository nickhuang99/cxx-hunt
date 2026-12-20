<!-- doc-class: normative -->
# 12-21 笔记 03：cppref 第三批 5 例（新页）—— 提交成功 + 8 编译器实测

时间：2026-12-20 14:20–14:27 CST（UTC 2026-12-20 06:21–06:23Z）

## 一、提交状态（action=query 回读验证，user=Nickhuang99）

| # | 页面 | 提交前 live 空白 | 提交 revid | 时间(UTC) | URL |
|---|---|---|---|---|---|
| 11 | cpp/atomic/atomic_init | `{{example}}` 空占位 | **192292** | 06:21:56Z | https://en.cppreference.com/w/cpp/atomic/atomic_init |
| 12 | cpp/atomic/atomic_signal_fence | `{{example}}` 空占位 | **192293** | 06:22:04Z | https://en.cppreference.com/w/cpp/atomic/atomic_signal_fence |
| 13 | cpp/filesystem/copy_symlink | `{{example}}` 空占位 | **192294** | 06:22:11Z | https://en.cppreference.com/w/cpp/filesystem/copy_symlink |
| 14 | cpp/filesystem/directory_options | `{{example}}` 空占位 | **192295** | 06:22:18Z | https://en.cppreference.com/w/cpp/filesystem/directory_options |
| 15 | cpp/iterator/incrementable_traits | `{{example}}` 空占位 | **192296** | 06:23:22Z | https://en.cppreference.com/w/cpp/iterator/incrementable_traits |

- 5 页均先用 `?action=raw` 实测 live 文本只有 `{{example}}` 空占位（不复用 12-19 的 7 例与 12-20 的 10 例）。
- 第 15 例首投 ratelimited（8 edits/60s），等 45s 重投成功。
- 回读：5/5 文本含 `|code=` 与 `|output=` 且非空（`evidence/cppref-revids-2026-12-21-verified.json`）。

## 二、8 编译器实测（-std=c++20 -fsyntax-only，5 例 × 8 = 40 格）

文件：`evidence/cppref-new-examples-2026-12-21-matrix.tsv` — **40/40 rc=0**（本批无 clang13 coroutine 那类环境互斥）。
运行验证：GCC 16.2.0 `-std=c++20` 5 例全编译+运行 rc=0（输出即 `|output=` 行）。
- 两例使用 `std::ofstream`（copy_symlink / directory_options），已补 `#include <fstream>` 并复跑通过。
