# 12-27 分析文：chrono 类型安全 vs format 不校验 vs parse 校验

（补交 12-27 未交付的 ≥800 字分析文。实测用 GCC 16.2.0，标准原文取本地 eel.is 2026-12-02 快照，提案原文取 open-std.org 的 P1361R2 2019-07-17 版。）

## 一、问题

12-26/12-27 提交的 chrono 例子中有一组 `formatter` 与 `operator<<` 用例。写它们时我发现一个不对称：
`std::chrono::day` 的构造函数不校验值（`day{42}` 合法构造，`ok()==false`），格式化输出仍会原样打印 "42"（不抛错），
而 `from_stream` 解析 "42" 会置 `failbit`。同一类型，三个入口（构造 / 格式化 / 解析）的校验强度完全不同。
这不是缺陷，而是标准刻意分层的设计。本文用标准原文和实测把三层说明白。

## 二、三层各自的规则（逐条引原文）

### 第 1 层：构造与成员——类型安全但不校验（[time.cal.day.members]）

`[time.cal.day.members]/1` 原文（本地快照 time.cal.day.members.html）：

> `constexpr explicit day(unsigned d) noexcept;`
> Effects: Initializes `d_` with `d`. The value held is unspecified if `d` is not in the range `[0, 255]`.

`/15`：

> `constexpr bool ok() const noexcept;`
> Returns: `1 <= d_ && d_ <= 31`.

也就是说，`day` 只是「一个 unsigned 的包装」，构造不抛、不检查；「是不是合法的一天」问 `ok()`。
GCC 16.2.0 实测：`day{42}.ok() = 0`，`day{15}.ok() = 1`。`month{13}.ok()`、`weekday{8}.ok()` 同样为 0。

### 第 2 层：格式化——不做语义校验，照单打印

`[time.format]` 的表 133 对 `%d` 只说「The day of month as a decimal number」，
对 `%a` 才写「If the value does not contain a valid weekday, an exception of type `format_error` is thrown」。
实测（GCC 16.2.0）：

- `std::format("{:%d}", day{42})` → 输出 `42`，不抛；
- `std::format("{:%a}", weekday{8})` → 抛 `format_error`，`what()` 为 `format error: invalid weekday`；
- `std::format("{:%b}", month{13})` → 抛 `format_error`，`format error: invalid month`。

同一 `format`，`%d` 对非法 `day` 静默通过，`%a`/`%b` 却抛 format_error。原因在标准表 133 的措辞差别：
只有「locale 名」类转换符（`%a/%A/%b/%B`）写了「值不合法就抛 `format_error`」，
数值类转换符（`%d/%m/%Y`）没有这句。所以**格式化不是校验入口**：它只负责「按你自己的数据输出」。

P1361R2（Integration of chrono with text formatting，2019-07-17）在 [time.format] 的编号段落里把这一点写得更明确
（P1361R2 第 16 段）：

> If the formatted object does not contain the information the conversion specifier refers to,
> `format_error` shall be thrown.

——「缺少信息」才抛，不是「值越界」就抛。P1361R2 还把 R0 的「the value written to the output is unspecified」
改成了「`format_error` shall be thrown」（Changes since R1 第一条末尾），但这条改动针对的是 [time.format]/16
的**缺信息**情形，并不覆盖数值转换符的越界。这就是标准分层：校验留给 `ok()` 与 `parse`。

### 第 3 层：解析——校验并置 failbit

`[time.cal.day.nonmembers]/8` 原文（本地快照 time.cal.day.nonmembers.html）：

> Effects: Attempts to parse the input stream `is` into the day `d` using the format flags given in the NTCTS `fmt`
> as specified in `[time.parse]`. If the parse fails to decode a valid day, `is.setstate(ios_base::failbit)` is called
> and `d` is not modified.

实测（GCC 16.2.0）：

- `is >> parse("%d", d)` 输入 "42" → `is.fail()==1`，`d.ok()==0`；
- 输入 "15" → `is.fail()==0`，`d.ok()==1`；
- `is >> parse("%u", w)` 输入 "8" → `failbit` 置位（`weekday` 只有 0–6）。

只有 `from_stream` / `parse` 这条路径会校验合法性并把失败告诉调用者；
这与 `operator<<` 的「不合法就照打」形成互补（`[time.cal.day.nonmembers]/7`：
`os << (d.ok() ? format("{:%d}", d) : format("{:%d} is not a valid day", d))`——`day` 的 `operator<<` 会附一句话，
而 `format` 没有这层包装）。

## 三、结论与写法建议

1. `day`/`month`/`weekday` 是**值域由调用者保证**的轻量值类型（`day{42}` 合法存在，只是 `ok()==false`）。
2. `std::format` 是**输出**，按数据原样渲染；只有「缺类型信息」或「locale 名类转换符拿到非法值」才抛 `format_error`。
   不要把 `format` 当校验入口。
3. `parse` / `from_stream` 是**唯一**的语义校验入口：非法值 → `failbit`，且 `d` 不被修改。
4. 写 chrono 示例时的正确写法：先 `ok()` 或先 `parse` 确认，再 `format`；要演示非法值就明确展示 `ok()==false`
   与 `format_error` 的分工，而不是假设 `format` 会替你拦。

## 四、与已提交例子的关系

- `cpp/chrono/day/formatter`（revid 193056）：用到 `day{15}` 合法值 + `parse` 拒 "2026-02-30"（`ok()` 检查），
  与上述第 3 层一致。
- `cpp/chrono/weekday_indexed/formatter`（revid 193075）：`%a %u` 输出 `Tue 2`；
  `%u` 在 [time.format] 表 133 里的定义是「ISO 8601 周内日 1–7（Monday=1）」，
  而 `weekday_indexed` 的 `%a` 打印的是 `weekday` 的名字，与 `index()` 无关（实测 `Fri[1]`/`Fri[2]`/`Fri[3]`
  的 `%u` 都是 `5`，即 Friday 的 ISO 编号）——这说明 `weekday_indexed` 的 formatter 只格式化其 `weekday()` 部分，
  索引只出现在无格式串的 `{}` 输出里（`Fri[3]`）。

## 五、引用清单

- 本地标准快照：`/mnt/sda3/diabloforum/cxx-2026-12-02/time.cal.day.members.html`、`time.cal.day.nonmembers.html`、
  `time.cal.wd.members.html`、`time.format.html`。
- P1361R2 原文：https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2019/p1361r2.pdf （2019-07-17，实测 HTTP 200 / 266,304 B）。
- 实测编译器：GCC 16.2.0（`/mnt/sda1/gccdev/install/bin/g++`，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）。

## 六、补充：为什么「类型安全」不等于「值域安全」

`day`/`month`/`weekday` 的优点是**类型安全**：`day + days` 只能和 `days` 运算，
`year_month_day{2026y, December, 26d}` 在编译期就把「年/月/日」混用挡住，
`std::chrono::February` 不会被误传成整数 `2`。但类型安全不等于**值域安全**：
`day{42}` 是合法的 `day` 类型对象（`ok()` 返回 false），就像 `int x = 42` 是合法的 `int`，
「42 能不能当日期用」是另一个问题，由 `ok()` / `parse` 回答。
把「格式化时不会自我校验」理解成实现遗漏，是把值域检查和格式化混为一谈；
标准把校验入口集中到 `parse`（解析）和 `ok()`（自检），输出层只管忠实呈现。
`std::format("{:%d}", day{42})` 输出 `42` 正是「忠实呈现」的表现——
如果它悄悄报错，反而无法把带非法值的 chrono 对象打印出来做诊断。
这一条和 P1361R2 的设计目标一致：让 chrono 与 `std::format` 的格式体系统一，
而不是在格式化层再复制一套值域校验。
