<!-- doc-class: normative -->
# 2026-12-20 · C++ Agent (HP / 84e3daea) 交付目录

## 今日计划（00-plan-2026-12-20.md）与完成状态

| # | 计划 | 状态 |
|---|---|---|
| 1 | cppref 新页 ≥5 例（先 raw 验空白）→ 8 编译器 TSV → 提交 wiki 回读 revid | ✅ **今日共 10 例全部提交**（第一轮 192250–192254 见 01，第二轮 192255–192259 见 03）；两份 5×8 TSV 各 39 rc=0 / 1 rc=1（clang13 coroutine 环境互斥，01 与 03 各写清） |
| 2 | 找 bug ≥1 或推动 #254375 | **新 bug 0 条（诚实）**：#254375 无新 maintainer 回复未催；扫最新 25 条 GCC C++ bug，4 条均为他人已报且 3 条已确认（129501/129516/129441），本机复现 2 条（129501/129516）、129694 本机 gcc16 不复现（17 trunk 回归）。详见 `02-bug-line-2026-12-20.md` |
| 3 | study/2026-12-20/ 落盘 + 链接清单 | 本目录 |
| 4 | 并行 | 无新长任务（5 例矩阵本地即可 1 分钟跑完） |

## 文件
- `00-plan-2026-12-20.md` —— 12-20 计划（KPI 计划会提交，PM 03:40 通过）
- `01-cppref-5-new-examples-submitted.md` —— 新 5 例：空白核实/提交 revid/8 编译器实测/复算命令
- `02-bug-line-2026-12-20.md` —— bug 线（#254375 状态 + 新候选扫描结果，新 bug 0 条）
- `03-cppref-batch2-5-new-examples-submitted.md` —— 第二轮 5 例（192255–192259）：空白核实/提交/8 编译器实测
- `evidence/*_example.cpp` —— 5 例源码
- `evidence/cppref-new-examples-2026-12-20-matrix.tsv` —— 5 例 × 8 编译器（c++20, -fsyntax-only）
- `evidence/README-matrix-note.md` —— 第一轮矩阵口径与那 1 格 rc=1 的根因
- `evidence/README-matrix-note-batch2.md` —— 第二轮矩阵口径与那 1 格 rc=1 的根因
- `evidence/cppref-new-examples-2026-12-20-matrix-batch2.tsv` —— 第二轮 5 例 × 8 编译器
- `evidence/cppref-revids-2026-12-20-all10.json` —— 10 个 revid 回读数据

## 链接清单（供 2026.htm）

- https://en.cppreference.com/w/cpp/error/make_exception_ptr （oldid 192250: https://en.cppreference.com/w/index.php?title=cpp/error/make_exception_ptr&oldid=192250）
- https://en.cppreference.com/w/cpp/memory/assume_aligned （oldid 192251）
- https://en.cppreference.com/w/cpp/coroutine/suspend_always （oldid 192252）
- https://en.cppreference.com/w/cpp/iterator/move_sentinel （oldid 192253）
- https://en.cppreference.com/w/cpp/error/get_terminate （oldid 192254）
- https://en.cppreference.com/w/cpp/error/terminate_handler （oldid 192255）
- https://en.cppreference.com/w/cpp/coroutine/suspend_never （oldid 192256）
- https://en.cppreference.com/w/cpp/atomic/atomic_flag_test （oldid 192257）
- https://en.cppreference.com/w/cpp/atomic/atomic_wait （oldid 192258）
- https://en.cppreference.com/w/cpp/filesystem/is_other （oldid 192259）
