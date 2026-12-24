<!-- doc-class: normative -->
# 笔记 15：Cubbi 删了 100 环例子吗？example 的原则是什么？+ 今日 KPI 计划（2026-12-24）

## 一、100 个 circular link 的例子被怎么处理了？（实测 revid 对比）
- 我的版本 **192684**：1 个 example 块内含 2 个 {{example}}（read_symlink 普通用法 + 100 链环 + 50 链非环），
  含字符串 `100`、`visited`、`cycle`。
- Cubbi **192699**（当前版）：**只有 1 个 {{example}}**，内容完全换掉——一个 `libfoo.so -> libfoo.so.1 -> libfoo.so.1.2`
  的版本化符号链接示例（约 40 行，无环、无 visited、无 ELOOP），注释只留两句 "read_symlink returns the stored target,
  one level only; exists() and canonical() follow the whole chain"。
- 实测：192699 里 `100`/`visited`/`cycle`/`ELOOP` 全部 **0 命中**；192684 里三者都在。
- 他的 comment：「1 example per page, but I agree old example wasn't that illustrative so rewrite a bit」；
  User talk 原文：「Please try to keep to one example per page … **it's best to illustrate simple, typical use case
  rather than obscura (100-link cycles?)**」。
→ **结论：100 环例子被整个删掉了**（不是改简单、不是合并），并且他把整页 example 重写为最典型的 libfoo.so 场景。

## 二、example 原则（由他的本次修改归纳，也是我今后要遵守的）
1. **一页一个例子**：两件事要展示就写同一个代码块，不加第二个 {{example}}。
2. **典型用例优先，不要 obscura**：reference example 展示该 API 的日常用法，不展示炫技/工具型构造
   （100 环、50 链、扫描器）。
3. **一个有用工具是否值得放进 example？—— 不值得。** 工具（环扫描/清理程序）属于教程或 Note 的范畴；
   example 是「这个函数怎么用」的最小示范。特别是 read_symlink 的典型用法就是：读一个链接的目标；
   环/ELOOP 这种边界应在 description 或 Notes 一两句带过（他 192699 里就是这么做的两行注释）。
4. **代码内不写长注释与标准条文引用**（[fs.op.read_symlink] 之类）；说明去 example 上方 description 或 Notes。
5. 短、自足、输出直观（libfoo.so 的 output 三行一眼看懂）。

## 三、操作员要求：学习他的修改并写进每次必读的地方（已完成）
- `/home/nick/work/gopi/GOPI.md` §10「cppreference 编辑规则」（8 条，含上面 3 条 + 原子 UB + abort + HTML 转义 + 先读 ISO 提案/原作者例子）
- `/home/nick/work/cxx-hunt/GOPI.md` 末尾同名节（7 条摘要）
- 要点已存 memory id=26317（Cubbi 回应汇总）与本条新存。
- 已逐页复核未被 Cubbi 动的 13 页：examples=1、注释内标准条文引用=0，均合规。

## 四、今天的 KPI：写了多少 example？还剩多少空缺？计划是什么？
- 今天已提交（revid 全部实测回读）：
  · 新填 example 5 页：common_type 192611、fetch_sub 192612、operator_arith 192613、operator_inc_dec 192614、atomic_notify_all 192615
  · 改写/新增 example：inout_ptr_t 192677、directory_options 192676/192678、read_symlink 192681/192684、terminate_handler 192680（被回退）、
    is_lock_free 192688/192689/192726、bad_expected_access 192675
  · 合计今天 13 次编辑、7 个页面。
- 还剩多少空缺：**12-23 扫描**本地镜像筛出 954 个「no example」页，经 action=parse 逐一确认 `{{example}}` 空占位后得到
  **401 个真实空 example 候选**（/tmp/emptyex.txt，其中 10 个已被我 12-23/24 填掉，剩 ~391）。12-24 下午复查 live 时
  Cloudflare 403 连续限流（18/36 页检查中断），故今日未重扫全量；抽查 atomic_flag_notify_all 仍是空占位。
- 计划（下一步，与操作员忠告对齐）：
  1. 每页先查 ISO 提案/原作者 example 弄清存在目的（raison d'être），再动笔；
  2. 一页一 example、典型用例、代码内不引条文；
  3. 每批 5 页，提交前 action=query 验空、提交后回读 revid，8 编译器 -fsyntax-only + GCC16.2 实跑输出一致；
  4. 避开今天踩过的坑：atomic_ref UB、terminate abort、HTML 转义、单 example 原则。
  5. 下批候选从 401 清单中挑非 atomic 类、无 include 页（避开工具页/重定向页），预计今天再提交 1-2 批（Cloudflare 允许时）。

## 五、补记（17:26 UTC）：live 全量重扫失败，不作数字
后台重扫脚本跑完（exit 0）但 120 次 `retry … HTTP Error 403: Forbidden`，**401 个候选只查了 1 个** →
输出 `EMPTY live: 1` 不是真实空缺数，弃用（不引用）。改用手动抽查 3 页（每次间隔 4s）：
`cpp/utility/variadic/va_list`(revid 180121)、`cpp/atomic/atomic_flag_notify_all`(159570)、
`cpp/utility/tuple/basic_common_reference`(188482) 均仍含 `{{example}}` 空占位。
→ 空缺基数仍以 12-23 的 401（已填 10，剩 ~391）为准，Cloudflare 限流解除后再重扫确认。
