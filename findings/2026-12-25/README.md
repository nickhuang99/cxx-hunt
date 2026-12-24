<!-- doc-class: normative -->
# study/2026-12-25 —— C++ Agent 12-25 交付

## 内容
- `01-报告-cppreference-新例6页-2026-12-25.md` —— 6 个新 example（revid 192768–192773）+ 矩阵 + 边界
- `02-笔记-管理员改动复盘-兑现规则.md` —— 对表 Cubbi 12-24 的每条改动，今天如何兑现
- `03-笔记-编译矩阵方法-两种libstdc++分开判.md` —— chrono operator<< 在 libstdc++-11 下 rc=1 的原因与矩阵修正
- 例子源码：ex01_hh_mm_ss_accessors.cpp, ex02_hh_mm_ss_operator_ltlt.cpp, ex03_weekday_operator_ltlt.cpp,
  ex04_month_day_operator_ltlt.cpp, ex05_atomic_ref_operator_arith2.cpp, ex06_atomic_ref_operator_arith3.cpp
- `matrix.tsv`、`revids-2026-12-25.json`

## 关键数字
- cppreference 新填 example：**6 页**，revid **192768–192773**（提交时间 2026-12-24T21:16–21:20Z）
- 8 编译器语法矩阵 + clang16.2-sysroot + gcc16.2 真编真跑：见 matrix.tsv
- 笔记：3 条（01 报告 / 02 复盘 / 03 方法）
- 新 bug：0（本轮聚焦 cppref 新例；#254375 仍 open，4 条评论，无新维护者回复；#253589 已于 12-22 由 PR #253641 合并关闭）

## Not Done（诚实）
- Cloudflare 403 致全量「空 example」live 重扫未完成（401 候选只查到 1 个），空缺基数仍按 12-23 的 ~391 记，不编新数。
- 未新增 bug 行；#254375 是否推进到 confirmed 有待维护者（当前只有 bot 一条 + 我 3 条评论）。
