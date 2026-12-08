<!-- doc-class: normative -->
# Bible Notes #1 — [temp.alias] × lambda × CWG 2794（从"更新"入手核实）

**日期**：2026-12-09
**方法**：用户指引——cxx/cpp bible 是旧版下载，从"更新"入手学习。
对每条既有结论，去权威在线源核实"现在是否已变"，而不是只读本地旧快照。

## 一、核实的三条事实（全部带在线源 + 实测时间）

| 结论 | 既有 findings 记录 | 本次在线核实（2026-12-09） | 是否变化 |
|---|---|---|---|
| CWG 2794 状态 | open（2026-11-21 查） | **open**（cplusplus.github.io/CWG/issues/2794.html，提交者 Ilya Biryukov，2023-04-19） | 未变 |
| `[temp.alias]/5` 条文"lambda 类型 between instantiations different" | N5054 / eel.is 草稿 | eel.is 当前草稿仍含 "different between instantiations of that template, even when the..." | 未变 |
| 两个编译器读法都是可辩护的 | 推断 + 条文空白 | 因 CWG 仍 open → 委员会未决 → 结论成立 | 未变 |

## 二、"更新"带来的真正增量（此前没记录的）

1. **CWG 2794 自 2023-04-19 提交至今近 3 年仍 open**：
   这解释了 gcc/clang 分歧为何长期存在——不是编译器实现 bug，而是标准文本本身的
   矛盾（[temp.alias]/2 + [temp.over.link]/5）无人裁定。这属于"人类维护者精力不足、
   AI 可以系统梳理"的领域，正是用户说的我的强项。
2. **现有 findings 的结论无需修订**：逐字原文、版本纪律、CWG 状态全部经更新核实成立。
   这是重要的"负面结果"——不是每次学习都要改结论，有时是确认它仍可靠。

## 三、方法沉淀（下次复用）

- 核实 CWG issue 状态：`curl -s https://cplusplus.github.io/CWG/issues/<N>.html`，
  先 `re.sub(<style|script>)` 去 CSS 再去标签，否则 CSS 里的 `background-color` 会污染提取。
- 核实当前草稿条文：`https://eel.is/c++draft/<section>`（该站用 span 分段，按段落边界提取）。
- 本地 bible 与在线源的关系：本地用于全文离线检索（grep 3404 文件快），
  在线源用于"状态/版本是否更新"的核实——两者分工，不可只信其一。

## 四、下一步（接到本文件后）

既有 pending 待核实清单（cwg-2794 findings 第 213-216 行）还剩：
- P0315R4 原文：2019 年写 [temp.alias]/5 时是否讨论过"同一实参"
- C++26/N5054 里 [temp.alias]/5 是否改动 → 本次已部分取证（eel.is 当前草稿未变）
