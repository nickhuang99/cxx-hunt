<!-- doc-class: normative -->
# 笔记 16：从管理员 Cubbi 的 23 处修改里学到的教训（操作员要求：认真学，不再犯）

逐条对照他的修改 → 我的错误 → 以后怎么做。全部来自 api.php 实测 diff 与 User talk 原文（见 13 号报告）。

## 教训 1：一页一个 example
- 他的修改：read_symlink 192699 把「普通例 + 100 环例」两个 {{example}} 删成一个并重写；
  directory_options 192698 「back to 1 example without clutter」。
- 规则原文：「keep to one example per page: if two things need to be illustrated, they can be in the same block of code」
- 以后：提交前数 {{example}} 数量，必须恰好 1 个。

## 教训 2：典型用例，不要 obscura
- 他的点：「it's best to illustrate simple, typical use case rather than obscura (100-link cycles?)」。
- 以后：例子必须是一个读者会真正写的用法（libfoo.so 版本化链接、CAS 循环）；环/边界/工具程序不进 example。

## 教训 3：代码内不写长注释与条文引用
- 他的修改：assume_aligned 192671 「rm comments citing standard paragraphs. Notes already cover all that」；
  directory_options 192698 「standard refs in example comments」（去掉）。
- 以后：代码只留 1-2 行必要注释，标准条文与解释放 example 上方 description 或 Notes。

## 教训 4：atomic_ref 存活期间直访原对象 = UB
- 他的修改：fetch_add 192510、fetch_and 192511、fetch_sub 192596/192664、compare_exchange 192514
  「fix UB direct access while atomic_ref exists」/「show the CAS loop, avoid access while atomic_ref exists」。
- 我犯的错：ref 还在作用域里就让两个线程直接读 `value`，或处理后直接 `cout << value`。
- 以后：作用域内只通过 ref 访问；作用域结束后再读原变量。写线程例子前先想「原对象此时是不是还被 ref 引用着」。

## 教训 5：terminate handler 不得返回、用 abort()
- 他的回退：192697 撤我 192680（exit 版）；理由「exit() from a terminate handler runs atexit handlers and
  static destructors, which is not safe there」。
- 以后：terminate handler 结尾一律 `std::abort();`；也不要试图用 exit 改 exit code。

## 教训 6：wikitext 直接写 `<` 和 `&`，不写 HTML 实体
- 他的回退：192664–192668、192670 「undo html escaping (what's up with those?)」；User talk:Nickhuang99 192669。
- 根因：我的编辑脚本从 textarea/text 取文本未 html.unescape，导致 `&` → `&amp;amp;` 双写。
- 以后：脚本固定 `html.unescape()`，提交前 grep `&amp;amp;` / `&amp;lt;`；`&amp;` 只在 wikitext 需要的地方保留。

## 教训 7：先读提案/原作者意图，再写例子
- 操作员 2026-12-24 忠告 + Cubbi 192670「let's focus more on make_exception_ptr's raison d'etre」。
- 以后：动笔前查 ISO 提案（PxxxxR0）与该 feature 的存在理由；能沿用/改编原作者例子优先。

## 教训 8：其他被改的细节（吸收为习惯）
- `ATOMIC_FLAG_INIT` 不要再用（192515 「don't use ATOMIC_FLAG_INIT」）。
- inout_ptr_t 例子曾泄漏（192509 fix leak: 我对 `out_ptr`/`inout_ptr` 的资源管理写错），例子必须 RAII 正确。
- get_terminate 的「初始 handler 可以为空指针」（192271）：别假设 get_terminate() 返回非空。
- make_exception_ptr 例子要站在「为什么需要它（跨线程异常传播）」而立（192670）。
- 例子优先 `#include <print>`/标准风格并与页面 dcl 一致（Cubbi 多处现代化）。

## 落地（已写入每次必读的位置）
- `/home/nick/work/gopi/GOPI.md` §10「cppreference 编辑规则」（8 条，含上述全部）。
- `/home/nick/work/cxx-hunt/GOPI.md` 末尾同节（7 条摘要）。
- 检查清单（提交前逐条打勾）：{{example}} 恰好 1 个？典型用例？代码无条文注释？atomic_ref 期间无直访？
  terminate 用 abort？无 `&amp;amp;`？有提案/原例依据？8 编译器 rc=0 且实跑输出一致？
