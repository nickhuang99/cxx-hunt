<!-- doc-class: normative -->
# 报告：cppreference 新 example（2026-12-26，第一批 12 页，已提交 4 页）

## 一、今天提交（官网已落地，revid 实测回读）
| # | 页面 | revid | 时间 (UTC) | 状态 |
|---|---|---|---|---|
| 1 | cpp/atomic/atomic_fetch_xor | 192992 | 2026-12-26T02:12:15Z | 已提交 |
| 2 | cpp/chrono/day/formatter | 192993 | 2026-12-26T02:13:03Z | 已提交 |
| 3 | cpp/chrono/weekday/formatter | 192994 | 2026-12-26T02:13:26Z | 已提交 |
| 4 | cpp/chrono/month_weekday/formatter | 192995 | 2026-12-26T02:14:00Z | 已提交 |

永久链接：`https://en.cppreference.com/w/index.php?oldid=<revid>`
（页面直链可能被 Cloudflare CDN 缓存滞后，加 `?cb=<random>` 或 oldid 可见最新。）

## 二、本地已写好 + 矩阵已跑通但**官网提交被 403 冷却拦下**（8 页待提交）
| 页面 | 文件 | since | 状态 |
|---|---|---|---|
| cpp/atomic/atomic/notify_all | ex02 | C++20 | 官网 403，待重试 |
| cpp/atomic/atomic/notify_one | ex03 | C++20 | 官网 403，待重试 |
| cpp/atomic/atomic_flag/notify_all | ex04 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/ranges/less | ex08 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/ranges/greater | ex09 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/bit_and_void | ex10 | C++14 | 官网 403，待重试 |
| cpp/utility/functional/reference_wrapper/reference_wrapper | ex11 | C++11 | 官网 403，待重试 |
| cpp/utility/functional/copyable_function | ex12 | C++26 | 官网 403，待重试 |

**重要发现（提交时实测）**：atomic/atomic/notify_all、atomic/atomic/notify_one、atomic_flag/notify_all
三页正文只是 `{{include page|cpp/atomic/atomic/notify_all|atomic}}` 之类的**模板转嵌**，
真正含 `{{example}}` 空占位的是 **Template:cpp/atomic/atomic/notify_all**（revid 191468，实测有 `===Example===\n{{example}}`）。
例子里写的 `std::atomic_wait` / `std::atomic_notify_all` 就是该模板页的 Example，
故这三页需改为编辑 Template 页（不是主页面）。已定位，待 403 冷却后按同样方式提交。

## 三、本地编译矩阵（matrix.tsv，12 例 × 10 列）
列：gcc11.4/14.4/15.3/16.2、clang13.0.1/17.0.6/22.1.8/23.1.7（均 `-fsyntax-only`）、
`clang(16.2-sysroot)`（clang22+23 用 `--gcc-install-dir=/mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0` 指 libstdc++16.2）、
`run_gcc16`（gcc16.2 真编真跑 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`，退出码）。
- 12/12 例 gcc16.2 真编真跑 rc=0，输出即报告里的代码输出。
- ex05/06/07（chrono formatter 三例）：gcc11.4 与 clang 默认链（libstdc++-11）rc=1，gcc14.4/15.3/16.2 rc=0
  且 clang22/23 + libstdc++16.2 rc=0 → 是 libstdc++ 11 缺 C++20 formatter 实现（实现年代差），非代码错。
- ex12 copyable_function（C++26）：只有 gcc16.2 rc=0，其余 11 格 rc=1（标准库尚无 C++26 copyable_function），
  属预期，不是缺陷。
- 其余 8 例：8/8 编译器 + sysroot 全 rc=0。

## 四、复现命令
```
# 单例矩阵（例）
g++-11 / g++14.4 / g++15.3 / g++16.2 -std=c++20 -fsyntax-only ex05_day_formatter.cpp
clang++ -std=c++20 -fsyntax-only -L/usr/lib/gcc/x86_64-linux-gnu/11 \
   -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 ex05_day_formatter.cpp
clang++(22/23) -std=c++20 -fsyntax-only --gcc-install-dir=/mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0 ex05_day_formatter.cpp
/mnt/sda1/gccdev/install/bin/g++ -std=c++20 ex05_day_formatter.cpp -o /tmp/t && LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /tmp/t
```

## 五、官网访问纪律（操作员 2026-12-26 指令）
- 本地做全部工作（候选读取本地镜像 /mnt/sda3/diabloforum/cpp-20250209；写 .cpp；跑矩阵）后才碰官网。
- 每页 1-2 请求（验空 query + submit + 回读 revid），间隔 ≥3-5s，遇 403 立即停手。
- 今天提交 4 页后出现 403 限流，已停手等待冷却，未继续重试。

## 附：operator 反馈 → atomic_fetch_xor 例子已改（revid 193007，2026-12-26T04:24:22Z）
操作员 12:2x 邮件：`oldid=192992` 的例子「应该打印得更友好，把二进制 bit 打出来，展示 XOR 之前与之后的状态」。
已改为用 `std::bitset<8>` 打印 8 位比特：
- before: 00001100（0x0C）
- xor   : 00001010（mask 0x0A）
- after : 00000110（0x06 = 0x0C ^ 0x0A）
- prev  : 00001100（atomic_fetch_xor 返回的旧值）
gcc16.2 真编真跑、8 编译器 `-std=c++11 -fsyntax-only` 全 rc=0；提交 revid 193007，parse/回读确认 bitset 代码与输出段落完整。

## 附二：day/formatter 例子重写（operator 反馈）—— day 无 locale 文本形态，真正存在理由是「类型安全 1-31 + ok()/parse 校验」

### 1) 原始提案 P1361R2 的 Motivation（原文，pdftotext 自 /tmp/p1361r2.pdf，1386 行）
P1361R2 "Integration of chrono with text formatting" (Zverovich/Engert/Hinnant) Motivation 六条：
1. 多对象 + 位置参数更简洁：`std::format("{0}'s birthday is {1:%Y-%m-%d}.\n", name, birthday)`（旧：`std::chrono::format`）
2. output iterator 支持 / 避免动态分配：`std::format_to_n(buf.data(), buf.size(), "{:%Y-%m-%d}", date)`
3. 防止重载歧义：`format("...", date)` 统一解析到 `std::format`
4. 支持 fill/width/precision/alignment：`std::format("{0:>15%Y-%m-%d}\n", birthday)`
5. 对整体对象而非部件控制 setw/setprecision：`std::format("{:>8}", weekday)`
6. 把 locale 传进 format：`std::format(std::locale{"fi_FI"}, "{:%c}", zt)`

P1361R2 wording 27.8.3.3（[time.cal.day.nonmembers]）对 day 的 operator<<：
"Effects: Inserts format(fmt, d) where fmt is "%d" widened to charT. If !d.ok(), appends with " is not a valid day"."
→ 提案里 day 只有 `%d` 一种形态，没有月份/星期名可本地化；「有效性」是 `ok()` 的概念。
（P1361R2 §5 Locale 说明 locale 传入来自 P0355 的 from_stream 结构、不是 day 特有；§7 Open Questions 说 chrono 的 parse 没有对等物。）

### 2) 实测结论：day 没有 locale 文本形态（与 locale 数据无关）
- `locale -a` 本机 503 条，`zh_CN.utf8` 存在；`std::locale::global(std::locale("zh_CN.utf8"))` 后：
  `{:L%c}` → "2026年12月26日 星期六 00时00分00秒"；`{:L%x}` → "2026年12月26日"；`{:L%p}` → "上午"
  → 中文 locale 数据是装的、能打汉字。
- 但 day 的 formatter 只有 `%d` / `%e`（与 `%Od`）两个**数字**转换符；`{:L%d}` `{:L%e}` `{:Oe}` 在 zh_CN/ru_RU/en_US/C 全部输出数字 15。
  `std::format("{:%B}", day{15})` 直接编译错误（libstdc++: "format argument does not contain the information"）。
  → 能打出「三月」「星期二」的是 month/weekday 的 `L%b` `L%B` `L%a` `L%A`（locale 字段），不是 day。
- 结论：day 这个类型只携带「1-31 的日号」一个数字，没有「名字」字段，所以它**本来就没有 locale 文本形态**（与 locale 数据无关，是类型设计如此）。

### 3) day 的真正存在理由：类型安全 + 校验（实测）
- `day{30}.ok()=true`、`day{31}.ok()=true`、`day{0}.ok()=false`、`day{32}.ok()=false`；
  构造不抛异常（day{100} 可构造但 ok()=false）；`std::format("{:%d}", day{100})` 仍打印 "100" —— **format 不校验**。
- `month_day{February, day{30}}.ok()=false`、`year_month_day{2026, February, 30}.ok()=false`；format 仍打印（如 "2026-04-31"）。
- **parse 会真正拒绝非法日期**：`parse("%Y-%m-%d", ymd)` 对 "2026-02-30" / "2026-04-31" fail；对 "2026-02-28" / "2024-02-29" ok。
  `parse("%d", day)` 接受 1-31、拒绝 0/32/99。
- 闰年由 `year_month_day_last{year, month_day_last{February}}` 处理：2026→28、2024→29。

### 4) 新例子（ex05_day_formatter.cpp，v2 已按操作员「显示能力边界 + 与 parse 结合」重写）
操作员 12-27 晨指示：这个例子要说明「day format 除了能打日期什么都不能打，要把能力的边界显示出来；另外与 parse 结合能形成一些功能」。
因此 v2 例子同时展示三件事：① 边界：`day` 的 `{:L%d}` 仍是 15（无 locale 名字），对比 `month` 的 `{:L%b}` 是 3月；
② 类型安全：`day{30}.ok()=true / day{32}.ok()=false`；③ 与 parse 结合：`parse("%Y-%m-%d", ymd)` 拒 2026-02-30、接受 2026-02-28（= 日历校验功能）。
（旧版本接：
```cpp
#include <chrono>
#include <format>
#include <iostream>
#include <sstream>
int main()
{
    using namespace std::chrono;
    std::cout << std::boolalpha
              << "day{15}.ok() = " << day{15}.ok() << '\n'
              << "day{30}.ok() = " << day{30}.ok() << '\n'
              << "day{32}.ok() = " << day{32}.ok() << '\n'
              << "day{0}.ok()  = " << day{0}.ok()  << '\n';
    std::cout << std::format("{:%d}", day{15}) << '\n';
    std::istringstream bad{"2026-02-30"}, good{"2026-02-28"};
    year_month_day ymd;
    if (bad >> parse("%Y-%m-%d", ymd)) std::cout << "parsed " << ymd << '\n';
    else std::cout << "rejected 2026-02-30\n";
    if (good >> parse("%Y-%m-%d", ymd)) std::cout << "parsed " << ymd << '\n';
}
```
输出（gcc16.2 真编真跑，rc=0）：
day{15}.ok() = true / day{30}.ok() = true / day{32}.ok() = false / day{0}.ok()  = false / 15 / rejected 2026-02-30 / parsed 2026-02-28
—— 直接展示「day 是类型安全的日 + ok() 判定 + parse 拒非法日期 + format 只打数字」。

### 5) 追问答案：为什么 month 有 locale 名字而 day 没有、locale 数据里有没有「日号的名字」
（操作员 12-26 追问：月可以、为什么日不行？「十五号」「26号」能不能打出来？）

- 标准原文对照（本地 ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02）：
  · [time.cal.month.nonmembers]/7：`operator<<` Effects = `m.ok() ? format(os.getloc(), "{:L%b}", m) : ...` → month 用 **L%b（locale 月份名）**；
  · [time.cal.day.nonmembers]/7：`d.ok() ? format("{:%d}", d) : format("{:%d} is not a valid day", d)` → day **只有 %d（十进制数字）**，无 L、无名字；
  · weekday 有 %a/%A（locale 星期名）。
- POSIX LC_TIME 数据表**没有「日号的名字」字段**：只有 abday/day、abmon/mon、am_pm。
  实测 `LC_ALL=zh_CN.utf8 locale -k LC_TIME`：`day="星期日;..."`、`mon="一月;...;十二月"`、`abmon="1月;...;12月"`、
  `d_fmt="%Y年%m月%d日"`、`d_t_fmt="%Y年%m月%d日 %A %H时%M分%S秒"`。
  → 中文的「日」是整日期模板 `d_fmt` 的**字面量**，不是 day 类型的本地化名字。
- 实测（gcc16.2 + zh_CN.utf8）：`{:L%d}` day{15} → 15；`{:L%e}` → 15；`{:L%b}` month{3} → 3月；`{:L%B}` → 三月；
  `{:L%a}` weekday{2} → 二；`{:L%A}` → 星期二；`{:L%x}` 整日期 → 2026年12月26日（strftime %x 同）。
- 结论：day 没有 locale 文本形态是标准设计（只带 1-31 数字），任何 locale 都打不出「十五号」/「26号」；
  要中文日期用整日期（year_month_day + `L%x`）或 month/weekday 的 L 名。

### 7) 「是不是我用错 format」的核查（web 搜索 + 第二台机器实测 + 标准原文）
操作员 12-27 问：会不会是我 format 用法不对？有没有在其他电脑上试过？让我 Google / 问 AI。
1. 标准原文 [time.format]/3（本地 ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/time.format.html）：
   "**If the formatted object does not contain the information the conversion specifier refers to, an exception of type format_error is thrown.**"
   → day 只含「日号」一个数，没有月份/星期信息，所以 `%b/%B/%a/%A` 对 day **按标准应当抛 format_error**（不是打不出，是抛异常）。
2. cppreference `cpp/chrono/day/formatter` 页面正文（web 搜索命中，en/ru/ko 镜像一致）：
   "The following format specifiers are recognized, but will cause std::format_error to be thrown: Month %b %h %B %m %Om ..."
   → 文档与标准一致：day 的 formatter 只有 `%d/%Od`（+ `%e` 等同）；%b/%B 是被识别但抛错的。
3. 第二台机器实测（sager, g++ 13.3.0）：`day %d=15`、`day L%d=15`、`day %b`→format_error、`day %B`→format_error、`month L%b=3月`、`month %b=Mar`
   —— 与 HP 的 gcc 14.4/15.3/16.2 逐行完全相同（本机 3 个版本 + sager 1 个版本 = 4 个 GCC）。
4. 实测（HP gcc16.2 + zh_CN.utf8）：`std::vformat("{:%b}", std::make_format_args(day{15}))` 抛
   `std::format_error: chrono format error: format argument does not contain the information required by the chrono-specs`。
5. 设计背景（P2372R1 原文）：C++20 起 chrono formatter 默认 locale-independent，`L` 选项是 opt-in 本地化
   （`std::format("{:L%S}",...)` 才是 localized）。day 的 L 选项存在、但 day 无任何依赖 locale 的转换符（只有 %Od 的 alt representation，本机实现等同 %d）。
6. 结论：用法没有错；这是标准规定（[time.format]/3 + day formatter 只定义 %d），两台机器四个 GCC 版本一致，文档一致。

### 8) ex05 例子 v3（操作员 12-27 指示：完整、可运行的 format_error 场景）
操作员：既然说能报 format error，例子就该着重表现「能检查这种 format error」，否则不理解它存在的意义。
ex05_day_formatter.cpp 改为 v3（1100+ B，已本地跑通；也是 8 编译器矩阵行对应的版本）：
```cpp
#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    day d{15};
    std::cout << std::format("{:%d}", d) << '\n';          // 15

    // day carries only the day-of-month number. %b/%B/%a ask for
    // information a day does not have: std::format_error at run time
    // (a literal "{:%b}" is rejected at compile time by consteval format_string)
    for (const char* spec : { "{:%b}", "{:%B}", "{:%a}" })
    {
        try {
            std::string out = std::vformat(spec, std::make_format_args(d));
            std::cout << spec << " -> " << out << '\n';
        } catch (const std::format_error& e) {
            std::cout << spec << " -> format_error: " << e.what() << '\n';
        }
    }

    // Contrast: month has that information, so the same specifier works
    std::cout << "month {:%b} -> " << std::format("{:%b}", month{3}) << '\n';   // Mar
}
```
实测输出（HP gcc16.2 + sager g++-13.3，两机逐行相同）：
```
15
{:%b} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
{:%B} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
{:%a} -> format_error: chrono format error: format argument does not contain the information required by the chrono-specs
month {:%b} -> Mar
```
另一个实测：把 `"{:%b}"` 写成**字面量** `std::format("{:%b}", day{15})`（不走 vformat）→ **编译期**报错
`error: call to consteval function 'std::basic_format_string<char, std::chrono::day>("{:%b}")' is not a constant expression`（rc=2）
—— 编译期就拦住，更说明「day 不能格式化月份名」是标准强约束。

### 9) 提交结果：v3 例子已提交官网成功 —— revid 193056（2026-12-26T20:15:58Z，Nickhuang99）
操作员 12-27 指示「提交给官网看能不能通过、管理员会不会打回来」。按 2026-12-26 已解除的 Cloudflare 403 窗口提交（单次，未批量）：
- 页面：cpp/chrono/day/formatter（原 revid 192993 → 新 **193056**，1566 字节 wikitext）
- 提交前 API 现读原文确认旧 example 块（const day d{15}; 15/15 两行）
- 提交内容（完整例）：
```cpp
#include <chrono>
#include <format>
#include <iostream>

int main()
{
    const std::chrono::day d{15};
    std::cout << std::format("{:%d}", d) << '\n'; // 15

    // a day holds only the day-of-month number: %b (month name) throws
    try {
        std::cout << std::vformat("{:%b}", std::make_format_args(d)) << '\n';
    } catch (const std::format_error&) {
        std::cout << "{:%b} -> format_error\n";
    }

    std::cout << std::format("{:%b}", std::chrono::month{3}) << '\n'; // Mar
}
```
output: `15` / `{:%b} -> format_error` / `Mar`
- 提交后用 API 回读 revid 193056 + parse 接口实测渲染：代码块完整、无 `{{!}}` 残留（parse HTML 中 0 处）、50594 字符页面正常。提交响应 `status 200 ok True`（无 loss of session data）。
- 截至提交时无管理员回退（页面 HEAD=193056）；后续观察管理员意见。
- 注意一个坑：`std::make_format_args(d)` 要求 lvalue，`day{15}` 临时量会编译错 —— 所以例子用 `const std::chrono::day d{15};`。

### 10) 操作员评审三点修改（12-27 晨）：ex03 改写、ex10 打比特、ex09 补 negative example
（1）ex03_atomic_notify_one —— 原例子只有一个 waiter，确实与 notify_all 无区别。改写为「4 个 waiter、逐个唤醒」：
`std::array<std::atomic<int>, 4> slot;` + `std::atomic<int> done`；4 个 worker 各自 `atomic_wait(&slot[i], 0)`，
主线程循环 i=0..3：`slot[i].store(1); atomic_notify_one(&slot[i]); sleep 50ms;` 打印 `notified i -> done = i`。
→ 每个 notify_one 精确唤醒一个线程；**不需要 mutex**（每个线程只加自己的 done.fetch_add）；sleep 给被唤醒线程运行时间，使「一个一个被唤醒、一个一个完成」可见。
运行（gcc16.2）：notified 1 -> done = 1 / 2 -> 2 / 3 -> 3 / 4 -> 4。

（2）ex10_bit_and_void —— 原例只打印 8 和 5，与位运算脱钩。改写为 bitset<8> 打印：
a=00001100, b=00001010, a&b=00001000; c=00001111, d=00000101, c&d=00000101。
→ 一眼看出 and_ 就是按位与。

（3）ex09_ranges_greater —— 操作员问「到底什么是 range？是不是必须同类型、可比较、满足 total order？继承兼容算不算？」补了 negative +
条文依据：
· 标准 [range.cmp]/6：`ranges::greater::operator()` **Constraints: T and U satisfy totally_ordered_with**。
· [concept.totallyordered]/2：`totally_ordered_with<T,U> = totally_ordered<T> && totally_ordered<U> && equality_comparable_with<T,U> && totally_ordered<common_reference_t<...>> && partially-ordered-with<T,U>`；
  `totally_ordered<T> = equality_comparable<T> && partially-ordered-with<T,T>`。
  → 不是「range」概念，是 comparison concept-constrained function object（std::ranges::greater 属于 [range.cmp]，不是 range 本身）。
· 实测（gcc16.2）:
  - `greater(2, 1.5)` = true → **int 和 double 可以比较**（`totally_ordered_with<int,double> = true`，有 common_reference）。
  - `std::is_invocable_v<ranges::greater, int, std::string>` = false（无 common_reference）。
  - `OnlyGreater`（只有 operator>）→ `is_invocable = false`、`totally_ordered_with<OnlyGreater,OnlyGreater> = false`（缺 ==/<，不满足 totally_ordered）。
  - `Derived : Base`（有 == 和 <）→ `common_reference_with<Derived,Base> = true` 但 `totally_ordered_with<Derived,Base> = false`、`is_invocable = false`
    → **继承关系「类型兼容」并不代表它能用 ranges::greater**（操作员猜想的反面被证实：继承不够）。
  - 六运算符齐全的 `SixWay` → true（正例）。
→ 新 ex09 输出同时给 positive 和 negative 的实测布尔值，并把 5 行结论写进注释。

### 11) ex09 第二次修正（操作员澄清）+ 三例已提交官网 revid 193059/193060/193061
操作员 12-27 澄清：他的意思是「**实现了 six-way 的类**，它的继承类和基类也应该 invocable——继承的 SixWay 方法自然具备 total order；你拿一个没写 six-way 的简单 Base/Derived，没有意义」。
我上轮 misread 了：拿 Base（只有 == 和 <）与 Derived : Base 做 negative，没有对准他的点。已重写 ex09：
- `struct SixWay`（六运算符齐全）→ `greater(SixWay{3},SixWay{2}) = true`
- `struct DerivedSix : SixWay {}` → `greater(DerivedSix{3},DerivedSix{2}) = true`；`greater(DerivedSix{3},SixWay{2}) = true`；`totally_ordered_with<DerivedSix,SixWay> = true`（common_reference_with 也 true）
- 保留两个 negative 作边界：只有 operator> 的 OnlyGreater → false；int vs std::string → false
- 保留 int vs double → true（不同类型，但 totally_ordered_with 成立，有 common_reference）
实测输出（gcc16.2）：2>1 true / 2>1.5 true / SixWay 3>2 true / DerivedSix 3>2 true / DerivedSix>SixWay true / OnlyGreater false / int,string false
说明：继承 SixWay 后运算符走基类实现，`std::totally_ordered<DerivedSix>` 成立（is_invocable true），印证操作员「实现了 six-way 之后自然就有 greater/less，不检查类型本身」。

提交结果（12-27 06:13–06:14 CST / 2026-12-26T21:13–21:14Z，均 status 200 ok）：
- cpp/atomic/atomic_notify_one → **revid 193059**
- cpp/utility/functional/ranges/greater → **revid 193060**
- cpp/utility/functional/bit_and_void → **revid 193061**
（同日已上：day/formatter 193056；atomic_fetch_xor 193007；weekday/formatter 192994；month_weekday/formatter 192995）
