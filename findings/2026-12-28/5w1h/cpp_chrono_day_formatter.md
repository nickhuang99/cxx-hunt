# 5W1H 报告：cpp/chrono/day/formatter（revid 193056）

- example 源码：`/home/nick/diabloforum/study/2026-12-26/examples/ex05_day_formatter.cpp`（1138 B）
- 页：https://en.cppreference.com/w/cpp/chrono/day/formatter（13-26 已提；本报告 12-28 补）

## 1. Why —— 委员会为什么引入它

- 动机原文（[time.format]/6，本地草案 cxx-2026-12-02/time.format.html）：
  「If the type being formatted does not contain the information that the format flag needs, an exception of type
  **format_error** is thrown. [Example 2: A duration does not contain enough information to format as a weekday. — end example]」
  同段 [time.format]/3：「If the formatted object does not contain the information the conversion specifier refers
  to, an exception of type format_error is thrown.」
- 要解决的问题：`std::chrono` 的 8 个日历类型（day/month/year/weekday/month_weekday/…）共用**同一张**格式说明符表
  [tab:time.format.spec]（%a %A %b %B %d %m %y %Y …）。有的说明符对某个类型**没有意义** ——
  `day` 只携带「几号」这一个数（[time.cal.day.overview]/1 "day represents a day of a month"），
  它没有月份名也没有星期名。规范必须说清：请求它没有的信息时怎么办（不是安静输出空串，而是抛 format_error）。
- 没有它会怎样的**反例（实测）**：
  - 对照 C 的 `strftime`（`/tmp/5w1h/strftime_cmp.c`，gcc -O1，输出 `strftime %b = Jan`）：
    把 `tm_mday=15` 喂给 `strftime("%b")`，它照样从 `tm_mon` 取字段打印 `Jan` ——
    旧式接口里「字段不属于这个对象」是调用者的责任，什么都没拦。
  - C++20 的 `day` 没有 `tm_mon` 可借：`std::format("{:%b}", day{15})` 必须做出决定 —— 它抛 format_error（见第 6 节实测）。
- 另外，chrono 的 formatter 是**编译期检查**的 format_string（[format.formatter] 的 consteval）：
  直接写 `std::format("{:%b}", day{15})` 在编译期就被拒（实测见第 6 节），运行期路径（vformat）才走到 throw。

## 2. What —— 它到底是什么

- `std::formatter<std::chrono::day, CharT>`（C++20）：按 [time.format] 的 chrono-format-spec 解析/格式化 `day`。
- **允许的说明符（12-28 更正，原稿写「只有 %d/%Od」是错的）**：`%d`、`%Od`、`%e`、`%Oe`
  （[time.format] 表：`%d` 单位数前补 0、`%e` 单位数前补空格；`O` 修饰符是 locale 的替代表示），以及
  `%n`（换行）/`%t`（tab）/`%%` 等字面量；**其余说明符**（如 `%o`）是 `invalid specifier in chrono-specs`，
  而需要 day 没有的信息的（`%b/%B/%a/%A`）→ `format_error`。实测见第 6 节的更正段。
- 失败形态两种：
  1) 格式串是编译期常量（`std::format`）：**编译期错误**（consteval format_string 校验）；
  2) 运行期格式串（`std::vformat`）：**运行期抛 `std::format_error`**。
- 条款：[time.format]/1（语法）、/3 与 /6（信息不足 → format_error）、[time.cal.day.overview]/1。

## 3. Where —— 在哪里用

- 头文件 `<chrono>` + `<format>`；语言版本 C++20（formatter 与 chrono 日历类型都是 C++20；`std::format` 是 C++20）。
- 适用类型：`std::formatter<std::chrono::day>`；相邻类型 `month`、`weekday`、`year_month_day`、`hh_mm_ss` 等也有各自 formatter，
  但**同一个说明符在不同类型上的合法性不同**（month 有 `%b`，day 没有）。
- 边界：`day` 与 `days`（`duration`）不是一回事；`day::ok()` 判断值是否在 1–31（不涉及格式化）。

## 4. When —— 什么时候用、什么时候不要用

- 正例：要打印 `day` 这个对象、格式串是固定的（如日志、报表）→ 用 `format("{:%d}", d)`；
  格式串来自配置/运行期字符串 → 用 `vformat` 并捕获 `format_error`。
- **反例（不要这样）**：把 `month`/`weekday` 的说明符（`%b/%B/%a`）直接套到 `day` 上，指望它「大概是空」或「输出 0」——
  它抛 `std::format_error`，未捕获会让程序 `std::terminate`。
- 另一个反例：写 `std::format("{:%b}", d)` 期望运行期才炸 —— 它在**编译期**就不通过（constval 校验），
  写测试时要覆盖运行期路径就得用 `vformat`（本 example 就是这么写的）。

## 5. Who —— 谁是读者

- 从 C 的 `strftime` 过来的人（习惯 tm 结构体什么字段都有、说明符随便套）、或第一次用 `std::chrono` formatter 的人。
- 看完能带走：chrono 的 formatter 不是「模板渲染器」，它会按对象真实携带的信息校验；
  说明符与类型不匹配时行为已经在标准里写死了（format_error），且有编译期/运行期两条检查路径。

## 6. How —— example 怎么说明上面的观点

- 第 11 行 `day d{15};` → 建立对象。
- 第 15 行 `std::format("{:%d}", d)` → 合法的说明符，输出 `15`（对应 What 的 `%d`；合法的还有 %e/%Od/%Oe，见 §6 更正）。
- 第 20-27 行的循环用 `std::vformat` 试 `{:%b}`/`{:%B}`/`{:%a}` 并 catch `std::format_error` → 逐条打出异常，
  对应 Why 的 [time.format]/6（信息不足抛 format_error）；**这里必须用 vformat**，因为常量写法过不了编译期（见下）。
- 第 30 行 `std::format("{:%b}", month{3})` → 对照：同样的说明符在 month 上合法（输出 `Mar`），
  证明错误来自 day 缺信息，不是说明符本身非法。
- 实测（g++ 16.2.0，`-std=c++20 -O1`，命令 `/mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O1 ex05_day_formatter.cpp`，
  `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）：
```
15
{:%b} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
{:%B} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
{:%a} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
month {:%b} -> Mar
```
- 编译期路径实测（`day_ce.cpp`：`std::format("{:%b}", day{15})`）：
  `error: call to consteval function 'std::basic_format_string<char, std::chrono::day>("{:%b}")' is not a constant expression`
  → 编译期拒绝，rc≠0。
- 诚实边界：只跑了 g++ 16.2.0；clang 17 带 libstdc++-11 未测（libstdc++ 11 没有 chrono formatter）；没测 MSVC；
  locale 相关（`{:L}`）未涉及。

## checkpoint

- 未查到：委员会是否有单独提案说明 chrono formatter 对「错误说明符抛 format_error」的动机段落
  （[time.format] 本身是 P0355R7/P1361R2 一系的措辞，本次**未逐段核实**该两篇的 Motivation 原文）；这里引的是标准正文条文，不是提案动机。
- 推断（标注）：把 `%b` 套给 day 是读者最常见的误用，这属于我的判断，不是标准原文。

## 7. 更正（2026-12-28 18:00，PM F4 裁决后）

- 错误：§2 原文写「允许的说明符只有 %d、%Od」；PM 实测推翻——`%e`、`%Oe` 也合法，
  出处 cppreference 模板 `Template:cpp/chrono/format_spec_rows/day` 同时列了 %d/%Od 与 %e/%Oe 两行。
- 本机复测（g++16.2 -std=c++20 -O1，`/tmp/5w1h/day_specs.cpp`，vformat 逐条，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）：
```
{:%d} -> [05] len=2
{:%e} -> [ 5] len=2
{:%Od} -> [05] len=2
{:%Oe} -> [ 5] len=2
{:%n} -> [换行] len=1
{:%t} -> [tab] len=1
{:%o} -> ERR chrono format error: invalid specifier in chrono-specs
{:%b} -> ERR chrono format error: format argument does not contain the information required by the chrono-specs
```
- 连带：ex05 第 11 行注释「%d is the only specifier it can format」同一处错。页面现为 **revid 193208**
  （Space Mission 12-27 19:49Z 重写，comment "in-house formatting; exception::what() is also shown (p=true)"），我的 193056 已非现版；
  按 PM 指示不回改页面，更正落在本报告。
- §4 的相关句子同步改为：正例用 `%d`/`%e` 等 day 真能提供的说明符；反例（把 month 的 %b/%B/%a 套给 day）不变。
