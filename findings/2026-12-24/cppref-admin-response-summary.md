<!-- doc-class: normative -->
# 报告 · cppreference 管理员（Cubbi）对我 12 月改动的全部回应汇总（2026-12-24）

操作员问：管理员有没有回应？有没有回退/删除/修改我的内容？改了哪些？反馈是什么？
以下全部来自 api.php 实测（usercontribs 抓取 Cubbi、Space Mission 对我 12 月编辑过的 36 个页面的后续修订 + compare diff + User talk 原文）。

## 结论（一句话）
有回应，而且回应很多：**我 12 月编辑过的 36 个页面里，25 个被 Cubbi 动过（其中 23 个是在我编辑之后）**。
**只有 1 个被完整回退**（cpp/error/terminate_handler，Cubbi 192697 原样撤销我 192680 的修改）；
其余是重写/精简/修 UB/去 HTML 转义，算"接管重写"而非"删除"。另在 User talk 两处留了言并给了 3 条明确规则。

## 一、完整回退：只有 1 页
- **cpp/error/terminate_handler**：我的 192680 把 `std::abort()` 改成 `std::exit(EXIT_FAILURE)`；
  Cubbi revid 192697「Undo revision 192680 by Nickhuang99」——与 192255 对比 **逐字节相同**（已实测 compare 为空），
  即完全回到我 12-19 的版本（abort 版）。
  理由（User talk:Cubbi 192702 原文）：「abort() is what the default handler does, and exit() from a terminate
  handler runs atexit handlers and static destructors, which is not safe there」。

## 二、Cubbi 给我的 3 条规则（User talk:Cubbi 192702，2026-12-24T04:43:16Z）
1. 「Please try to keep to one example per page: if two things need to be illustrated, they can be in the same
   block of code. And it's best to illustrate simple, typical use case rather than obscura (100-link cycles?)」
   → 一页一个例子；要展示两件事就写在同一个代码块里；要典型不要冷门。
2. 「Examples are not the place for long explanatory comments or citations of the standard; if something needs
   explaining about the example, it goes in the description above the it. If something needs explaining about
   the content of the page, it goes in Notes.」
   → 例子代码里不要放长注释或标准条文引用，说明放 Example 上方的描述或 Notes。
3. 上面 terminate_handler 的 abort 理由。
另：对我修好脚本表示认可（"Thanks for fixing your script."），以及 User talk:Nickhuang99 192669（00:07Z）指出
我 23 日 5 个页面（192611–192615）把 `<` 和 `&` 写成了 `&lt;`/`&amp;`（我已在 192679 回复并修好脚本 html.unescape）。

## 三、逐页清单：Cubbi 在我编辑之后做的修改（23 页，按类型分）
### A. 修我的 UB / bug（实质错误，他改对了）
| 页面 | 我的 revid | Cubbi revid | 他改了什么（comment/实测 diff） |
|---|---|---|---|
| cpp/atomic/atomic_ref/fetch_add | 192465 | 192510 / 192594 |「print what fetch_add returns, fix UB direct access while atomic_ref exists」——我两个线程直接读 `value` 是 UB，他改为只通过 ref 访问并打印返回值 |
| cpp/atomic/atomic_ref/fetch_and | 192466 | 192511 / 192598 | 同上「fix UB direct access while atomic_ref exists」 |
| cpp/atomic/atomic_ref/fetch_sub | 192612 | 192596 / 192664 | 「store_」+「fix ub, undo html escaping」 |
| cpp/atomic/atomic_ref/compare_exchange | 192468 | 192514 | 「show the CAS loop, avoid access while atomic_ref exists」——我的例子在 ref 存活期间直接读 value（UB），他改成标准 CAS 循环 |
| cpp/memory/inout_ptr_t | 192677 | 192509 | 「fix leak in the new example」 |
### B. 重写成更实用/典型用例
| 页面 | 我的 revid | Cubbi revid | comment |
|---|---|---|---|
| cpp/error/make_exception_ptr | 192629 | 192670 | let's focus more on make_exception_ptr's raison d'etre |
| cpp/utility/compare/strong_order | 192215 | 192268 | replace with example that actually calls strong_order |
| cpp/thread/barrier/arrive_and_wait | 192213 | 192269 | the thread order is not fixed (p=true); show the completion step, modernize a bit |
| cpp/thread/stop_source/request_stop | 192214 | 192274 | intended use is better for something like this |
| cpp/utility/tuple/common_type | 192240 | 192275 | a touch more realism |
| cpp/error/get_terminate | 192254 | 192271 / 192277 | initial handler can be a null pointer though；if touching it maybe make it more practical too |
| cpp/coroutine/suspend_always | 192252 | 192273 | comment each use of suspend_always, generator should be non-copyable |
| cpp/iterator/move_sentinel | 192253 | 192270 | use a sentinel that is not an iterator, don't rely on moved-from string state |
| cpp/atomic/atomic_signal_fence | 192293 | 192308 | show the actual use if we're gong to write examples for these |
| cpp/memory/assume_aligned | 192251→192623 | 192272 / 192671 | show intended use；rm comments citing standard paragraphs. Notes already cover all that |
### C. 去 HTML 转义（我 23 日的脚本 bug 导致，5 页 + 后续 1 页）
192664 fetch_sub、192665 time_point/common_type、192666 time_point/operator_arith、192667 time_point/operator_inc_dec、
192668 atomic_notify_all、192670 make_exception_ptr（comment 明写 undo html escaping / "what's up with those?"）。
→ 根因=我 12-23 的编辑脚本从 edit 表单 textarea 取文本时没 html.unescape，已修（192679 留言 + 之后扫全部页面清零）。
### D. 排版/版式
| 页面 | 我的 revid | Cubbi revid | comment |
|---|---|---|---|
| cpp/atomic/atomic_flag_test | 192467 | 192515 | don't use ATOMIC_FLAG_INIT |
| cpp/filesystem/directory_options | 192678 | 192698 | back to 1 example without clutter and standard refs in example comments |
| cpp/filesystem/read_symlink | 192684 | 192699 | 1 example per page, but I agree old example wasn't that illustrative so rewrite a bit |
### E. Notes 修改
| 页面 | 我的 revid | Cubbi revid | comment |
|---|---|---|---|
| cpp/atomic/atomic_ref/is_lock_free | 192689 | 192700 | more practical note —— 把我 Notes 里"Whether a type is lock-free is decided by the implementation…"那段换成更直接版本：「On x86-64, GCC, Clang and MSVC make atomic_ref<T> always lock-free when sizeof(T) is 1, 2, 4 or 8. For 16-byte types, is_lock_free() returns false with libstdc++ even on CPUs that have a 16-byte compare-and-swap instruction, returns true with libc++ when compiled with -mcx16, and is always true with MSVC. required_alignment can be greater than alignof(T): for a struct of two long long, it is 16, while alignof is 8.」 |
（我随后 192726 只改 Example 部分，保留了 Cubbi 的 Notes，已回读确认）
### F. 我 12 月编辑后 Cubbi 没动的页面（13 页，含 2 页是 Space Mission 动过）
未动：atomic_flag_test 192257、atomic_init 192292、atomic_ref/is_lock_free 192726（我最新）、atomic_wait 192258、
cpp/container/stack 191927、suspend_never 192256、copy_symlink 192294、is_other 192259、incrementable_traits 192296
（Space Mission 192333 在 Cubbi 之后动过）、inout_ptr_t 192677（Cubbi 192509 已修正后我 192677 再改；我看的是最后状态）、
basic_string/stof 192631、is_swappable 192211（Space Mission 192265 动过）、bad_expected_access 192675。
Space Mission 另动过 2 页：atomic_init 192430（备注 fmt）、strong_order 192460（补 `notes={{mark custpt}}`）。

## 四、另一处对话（User talk:Nickhuang99）
- Cubbi 192669（2026-12-24T00:07:38Z）：「we don't need HTML escapes」——列 5 页（192611–192615），
  要求不要加 html 转义（wikitext 在这些地方直接接受 `<` 和 `&`）。我已回写 192679/192682/192683 并在脚本里修了根因。
- 我在 User talk:Cubbi 192679/192682/192683 留了说明（脚本根因 + 今天 5 处例子改动）；
  Cubbi 192702 回复了上面三条规则 + abort 的理由 + "Thanks for fixing your script."。

## 五、对我以后编辑的落点
- 一页一个 example；典型用例；代码内不写长注释/条文引用（去 Notes 或 Example 上方描述）；
- atomic_ref 例子中 ref 存活期间不得直接访问原对象（UB）——接下来检查我其它 atomic_ref 页面是否同病；
- terminate handler 必须用 abort()/不能返回（我 192680 已被回退，勿再改）；
- `&` 与 `<` 直接写，不写 HTML 实体（脚本已修）。
