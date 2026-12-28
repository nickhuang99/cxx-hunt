# 5W1H 报告：cpp/chrono/weekday_last/operator_ltlt（revid 193078）

- example 源码：`study/2026-12-27/examples/ex20_weekday_last_operator_ltlt.cpp`（209 B，最短一条）
- 页：https://en.cppreference.com/w/cpp/chrono/weekday_last/operator_ltlt

## 1. Why —— 委员会为什么引入它

- 条文原文（[time.cal.wdlast.nonmembers]/2，本地草案 time.cal.wdlast.nonmembers.html）：
  「Effects: Equivalent to: `return os << format(os.getloc(), STATICALLY-WIDEN<charT>("{:L}[last]"), wdl.weekday());`」
- 要解决的问题：`weekday_last` 表示「某个月的最后一个星期几」（[time.cal.wdlast.overview]/1），它是一个**日历值类型**；
  没有 `operator<<` 时它没法直接放流里（也没法放进 error message / 日志），只能手写格式化。
  标准给它 `operator<<`，并规定**复用 chrono 的 formatter**、**走 locale**（`os.getloc()`）、**外加字面量 `[last]`**。
- 没有它会怎样（反例 / 实测）：`weekday_last` 去掉 `operator<<` 就编译不过（无 `operator<<` 候选）。
  更实际的「坑」对照：**不区分 `weekday_last` 与 `weekday`** 的话看不出它是「最后那个」——
  实测 `std::cout << weekday{Friday}` 打 `Fri`，`weekday_last{Friday}` 打 `Fri[last]`（后缀由条文写死）。
  另外 `weekday_last` 与 `month_weekday_last`（`month/day`）的串不同（后者 `{:L}/{:L}`，见 [time.cal.mwdlast.nonmembers]/2 原文：
  `STATICALLY-WIDEN<charT>("{:L}/{:L}")`）。
- 委员会动机出处：这是 P0355R7（chrono 日历）一系加入的 `operator<<`；**本次未逐字核 P0355R7 的 Motivation 段**，
  这里引的是标准正文 [time.cal.wdlast.nonmembers]/2 的 Effects 原文。

## 2. What —— 它到底是什么

- `template<class charT, class traits> basic_ostream<charT,traits>& operator<<(basic_ostream<...>& os, const weekday_last& wdl);`
- 效果：等价于 `os << format(os.getloc(), L"{:L}[last]", wdl.weekday())`：
  先按 locale 格式化 weekday（`{:L}` = 用本地化名字），再接字面量 `[last]`。
- 对无效 weekday（`weekday{8}`，[time.cal.wd.overview]/1 允许 0..6 之外的 unsigned）输出 `8 is not a valid weekday[last]`
  （这是 formatter 对无效值的行为，实测见第 6 节）。
- 语言版本 C++20；头文件 `<chrono>`。

## 3. Where —— 在这里用

- 任何要打印 `weekday_last` 的场合：日志、测试输出、异常信息。
- 与相邻类型边界：
  - `weekday` 的 `operator<<`：无 `[last]` 后缀，`%a` 名；
  - `month_weekday_last` 的 `operator<<`：`{:L}/{:L}`（slot+name 连接）；
  - `weekday_indexed`（`weekday[index]`，第 n 个星期几）是另一个类型，后缀 `[n]`。
  - `format("{:%a}", weekday_last{...})` 走 formatter 而不是 `operator<<`（后者会加 `[last]`）。

## 4. When —— 什么时候用 / 什么时候不要用

- 正例：`std::cout << weekday_last{Friday}` → `Fri[last]`（本 example）。
- 反例 1（不该指望）：以为 `operator<<` 不受 locale 影响 —— 条文写的是 `os.getloc()`，**漏写 `imbue` 时 locale 不生效**（见 §7 更正实测）。
- 反例 2（不该用）：要在 JSON/机器可读输出里用 `operator<<` —— 它插 `[last]` 字面量，不是 ISO 格式（ISO 用 `%a` 形），机器解析会挂。

## 5. Who —— 谁是读者

- 第一次用 `std::chrono` 日历类型的人：想打印一个「某月最后一个星期几」却发现它不是 `weekday`。
- 看完能带走：这个 `operator<<` 不是简单 `<< weekday()`，它把「last」这个语义写进输出；且它 respect `os.getloc()`。

## 6. How —— example 怎么说明观点

- example 只有 5 行：`weekday_last{Friday}`、`weekday_last{Monday}` 两次 `<<`，输出 `Fri[last]` / `Mon[last]`。
  - 它说明了 What：输出带 `[last]` 后缀；至少让读者拿到「值与说明」。
  - **弱点（诚实）**：它没有对照 `weekday`（无 `[last]`）或 `month_weekday_last`，也没测无效值。
    按规范 §二.2「有对照」这一条，本 example 自身**未含对照**（对照在报告第 1/2 节与下面的实测里，不在 example 源码内）。
- 实测（g++ 16.2.0 -std=c++20 -O1，`wl.cpp`）：
```
Fri
Fri[last]
8 is not a valid weekday|8 is not a valid weekday[last]
```
  （第二行起是 `weekday{Friday}<<` 与 `weekday_last{Friday}<<`；第三行是无效值 `weekday{8}` / `weekday_last{weekday{8}}`）
- 另测 locale：`C` 与 `zh_CN.UTF-8` 下 `weekday_last{Friday}` 都打印 `Fri[last]`（`wl_locale.cpp`）；
  `ok()`：weekday{Friday}.ok()=1, weekday{7}.ok()=1, weekday{8}.ok()=0, weekday_last{Friday}.ok()=1, weekday_last{weekday{8}}.ok()=0（`wl_ok.cpp`）。
- 诚实边界：只测 g++16.2.0；clang 未测（chrono 日历需较新 libstdc++）；MSVC 未测。

## checkpoint

- locale 实测：C 与 zh_CN 输出相同（`Fri[last]`）——**我未能观测到 locale 差别**，原因是 glibc zh_CN 的 abday 头几项可能是英文，未证实；不写「locale 改变输出」。
- 未逐字读 P0355R7 Motivation。
- 「本 example 只有两行输出、无对照」已在 §6 诚实标注，是否算不满足规范 §二.2 由 PM 判。

## 7. 更正（2026-12-28 18:00，PM F4 + F5 裁决后）

### 7.1 F4：locale 结论错了，原因是我的测法有 bug

- 原稿说「C 与 zh_CN 都打印 Fri[last]，未观察到差别，原因可能是 glibc abday 是英文」—— **错**。
  我的 `wl_locale.cpp` 在 `std::cout` 已构造之后才调 `std::locale::global()`，而 `cout` 的 locale 在构造时就固定了。
- 正确测法 `wl_locale2.cpp`：`std::cout.imbue(std::locale("zh_CN.UTF-8"))`。实测（g++16.2 -std=c++20 -O1）：
```
C  : Fri[last] | Fri
zh : 五[last] | 五
```
  → locale **确实**改变输出（中文星期名）；删掉「glibc abday 是英文」那条推断。
  这条本身是 P6 深度加分点：`operator<<` 用 `os.getloc()`，locale 在 cout 构造时注入、要改变须 `imbue`。

### 7.2 F5：example 无对照 → 重写草案（先报 PM 审，未提交）

`/tmp/5w1h/wl_new.cpp`（8 行，实测输出）：
```
Fri                             // weekday{Friday}：无 [last] 后缀
Fri[last]                       // weekday_last{Friday}
8 is not a valid weekday|8 is not a valid weekday[last]   // 无效值 weekday{8} / weekday_last{weekday{8}}
```
- 对照 1：`weekday` vs `weekday_last`（有/无 `[last]`）；
- 对照 2：无效值（[time.cal.wd.overview]/1 允许 0..6 之外的值，formatter 打 "is not a valid weekday"）。
- 未提交；等 PM 点头。

## 8. 18:30 事实核对：现页 example 仍是我的（revid 193144）

API 回读：193078（我的提交）→ 193144（Cubbi 2026-12-26T23:28:51Z，**唯一差异=删了一行 `|p=true`**，example 逐字未变）。
→ 我提议的 wl_new.cpp 替换文本仍可直接用在现页；差异 old=>new 见同目录 replacements-for-pm.md §1（等 PM 点头，未提交）。
