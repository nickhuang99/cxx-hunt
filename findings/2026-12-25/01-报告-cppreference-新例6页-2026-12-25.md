<!-- doc-class: normative -->
# 12-25 cppreference 新例 6 页（全部新填 `{{example}}` 空占位）

按 12-24 管理员 Cubbi 的规则写：一页一个 example、典型用例、代码内不写条文注释、无 HTML 实体、写完 8 编译器实跑。

| # | 页面 | revid | 时间 (UTC) | 提交者 |
|---|---|---|---|---|
| 1 | cpp/chrono/hh_mm_ss/accessors | 192768 | 2026-12-24T21:16:46Z | Nickhuang99 |
| 2 | cpp/chrono/hh_mm_ss/operator_ltlt | 192769 | 2026-12-24T21:17:59Z | Nickhuang99 |
| 3 | cpp/chrono/weekday/operator_ltlt | 192770 | 2026-12-24T21:18:36Z | Nickhuang99 |
| 4 | cpp/chrono/month_day/operator_ltlt | 192771 | 2026-12-24T21:18:56Z | Nickhuang99 |
| 5 | cpp/atomic/atomic_ref/operator_arith2 | 192772 | 2026-12-24T21:19:50Z | Nickhuang99 |
| 6 | cpp/atomic/atomic_ref/operator_arith3 | 192773 | 2026-12-24T21:20:09Z | Nickhuang99 |

每页提交前用 action=query 验过仍是空 `{{example}}`；提交后用 action=query / action=parse 回读：
- 6 页全部 revid 192768–192773，`{{example}}` 空占位已消失；
- 渲染核对：action=parse 取 Example 段 `<pre>`，代码与原文件逐字一致（`ref &= 0b1010; ref |= ...`、`weekday{0}` 等）；
- `{{!}}` 只出现在含 `|=` 的那一页（原子 ref 的 |= 转义），其余 0 个。

## 编译矩阵（本机 8 编译器 -fsyntax-only + gcc16.2 真编真跑）
见 `matrix.tsv`。核心结果：
- ex01/05/06（hh_mm_ss::accessors、atomic_ref operator+=/-=、&=,|=,^=）：8/8 编译器 rc=0；
- ex02/03/04（chrono 的 `operator<<` 输出：hh_mm_ss / weekday / month_day）：**gcc 11.4 与 clang 13/17/22/23 默认链 libstdc++-11 时 rc=1**
  （libstdc++ 11 的 `std::chrono` 流输出/format 支持不全），gcc 14.4/15.3/16.2 rc=0，clang 加 `--gcc-install-dir=/mnt/sda1/gccdev/install`（libstdc++ 16.2）后 rc=0；
  这是**头文件实现年代**的差别（C++20 的 `operator<<` for chrono 类型是 P1361/P2372 后补的），不是代码错误；真编真跑 GCC 16.2 输出与页面 `|output=` 逐行一致。
- 审查点：页面 `|output=` 是在 GCC 16.2 + glibc locale 下实跑得到的（`Sun / Wed / 10 is not a valid weekday`、`Dec/25 / Feb/29`、`01:02:03 / 01:02:03.500 / -01:02:03`）。

## 数据
- 6 个例子源码：ex01…ex06_*.cpp
- 矩阵：matrix.tsv（10 列：8 编译器 + clang16.2-sysroot + run_gcc16）
- revid：revids-2026-12-25.json
