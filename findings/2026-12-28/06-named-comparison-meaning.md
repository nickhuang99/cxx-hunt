# named comparison 存在的意义（我的理解）

> 写给一个从 C 过来、只用过 `strcmp` 和 `bool operator<` 的人。
> 本目录 e_compare_meaning.cpp（5+1 个实验，本机 g++ 16.2.0 实测，outputs.txt 为原样输出）；
> ISO646 实验：iso646_test.cpp / iso646_lt.cpp；P0515R3 原文（本地 /tmp/p0515r3.pdf，pdftotext 出的文本）
> 引用处标注 § 小节号 + 页码（P0515 R3, 2017-11-10）。

## 一、它不是为了给「看符号不舒服的人」一个文字版

先回答那个直白的问题。实测（本机 g++ 16.2.0 -std=c++20）：

- **ISO646 只有 11 个替代记号**（`<iso646.h>`，本机 `/usr/share/castxml/clang/include/iso646.h` 同）：
  **10 个逻辑/位运算** `and` `and_eq` `bitand` `bitor` `not` `not_eq` `or` `or_eq` `xor` `xor_eq`
  （对应 `&& &= & | ! != || |= ^ ^=`）+ **`compl`（一元 `~`，第 11 个）** ——
  注意 `compl` 是**一元**：实测 `a compl b` → `error: expected ')' before 'compl' token`（iso646_compl_binary_bad.cpp），
  只有 `compl a` 合法（iso646_list.cpp 跑通）。
  再说一遍：**这里没有任何 > < >= <= == != 的别名**。
- **没有任何关系运算的替代记号**。实测写 `a lt b`：
  `error: expected ')' before 'lt'`（iso646_lt.cpp）；`le`/`ge`/`eq`/`ne` 同样不存在。
  13 个运算符表达式（`== != < > <= >= && || & | ^ ~ !`）全部编译通过 —— 就是没有 `<`/`>`/`<=`/`>=`/`==`/`!=` 的文字别名。

所以 `std::is_lt` / `is_gt` / `is_eq` / `is_neq` / `is_lteq` / `is_gteq` **不是** ISO646 的补齐，
它们不写 `<` 而是写 `is_lt(x)`，其参数是**一个三路比较结果对象**（`<=>` 的返回值），不是两个操作数。
它们存在是因为下面这件事：

## 二、真正的意义：把「头脑里那个模糊的 partial order / total order」规范成类型

P0515R3 §2.1 Comparison categories（p.9）：

> We define five comparison categories as std:: types (see also §3). …
> Notes: **Making them types enables using the type system to guide generation of the correct appropriate related
> comparisons**, and allows future standard algorithms to perform better checking.

P0515R3 §1.2 Design principles（p.2）：

> **Be consistent**: … all types can get all the comparison operators they want by uniformly writing the same
> function, the three-way comparison operator `<=>`, and **express the kind of comparison they support by the
> returned comparison category type** (e.g., returning `strong_ordering` vs. `weak_ordering`).

我的理解：C 的世界里，「比较」的结果只有 **bool**（或 `strcmp` 的 int，只看符号）。bool 是**两态**，
它把「小于」和「不可比」压进同一个 `false`。C++20 把比较的**种类**变成一个**类型**：
`strong_ordering`（less/equal/greater）、`weak_ordering`（less/equivalent/greater）、
`partial_ordering`（less/equivalent/greater/**unordered**）。
于是「这个类型是强序还是偏序」这件事从注释/文档里走进了类型系统，编译器能检查、算法能重载。

P0515R3 §2.2.2（p.11）里 Sutter 自己列了 `<=>` 为什么是**运算符**而不是命名函数（"Operator vs named function"）：
> I prefer a new operator for `<=>`, instead of a named function such as `compare`, for two main reasons:
> (1) It is symmetric with `==`, `!=`, `<`, `<=`, `>`, and `>=`. (2) It avoids collision on a common name …

而命名函数族（`strong_order`/`weak_order`/`partial_order`、`is_lt` 等）在 §2.5（p.17–19）被定位为
**库作者和定制化**用的（"the algorithms are expected to see only rare use by library writers building algorithms"），
它们不是 `<=>` 的替代品，而是**按不同序种类强制转换**的问询口：
- `strong_order` = 强全序（相等⇒可替换）；IEEE 浮点用 totalOrder（§2.5 p.19 的 explicit specialization）；
- `weak_order` = 弱序（相等不必可替换）；
- `partial_order` = 偏序，允许 unordered；
- `is_lt/is_eq/is_gt/...` 把三路结果变成算法要的 bool 谓词（且 `is_lt(unordered)` 是 false，但 `is_neq(unordered)` 是 true）。

## 三、标准条文 [cmp.alg] 的 CPO 定义（本地草案 /mnt/sda3/diabloforum/cxx-2026-12-02/cmp.alg.html）

`strong_order(E,F)` / `weak_order(E,F)` / `partial_order(E,F)` 都是 customization point object，按顺序查：

| 步骤 | strong_order | weak_order | partial_order |
|---|---|---|---|
| 0 | decay 后类型不同 → ill-formed | 同 | 同 |
| 1 | ADL 找到的 `strong_order` 可用 → 用它 | ADL `weak_order` | ADL `partial_order` |
| 2 | 浮点类型 → 按 ISO/IEC 60559 totalOrder | 浮点 → 按 §2.3 的等价类序列（负 NaN 一族 → −∞ → … → +∞ → 正 NaN 一族） | —（无浮点特殊层） |
| 3 | `compare_three_way()(E,F)` 可用 → 强转 | `compare_three_way()(E,F)` → 强转 | `compare_three_way()(E,F)` → 强转 |
| 4 | 没有；→ ill-formed | 否则 `strong_order(E,F)` → 转 weak | 否则 `weak_order(E,F)` → 转 partial |
| 5 | — | 没有；→ ill-formed | 没有；→ ill-formed |

> 一条容易漏的差别：`partial_order` 的链是 `compare_three_way → weak_order`，**没有**再往 `strong_order`；而 `weak_order` 的链是 `compare_three_way → strong_order`（[cmp.alg]/2.5）。
> 所以「有 strong 就有 weak，有 weak 就有 partial」是转换方向，不是反向。

**fallback 三兄弟**（[cmp.alg]/4–6）：
- `compare_strong_order_fallback(E,F)`：`strong_order(E,F)` → 否则若 `E==F` 且 `E<F` 都 well-formed 且模型 boolean-testable → `E==F ? equal : E<F ? less : greater`；
- `compare_weak_order_fallback(E,F)`：同样，值换 `equivalent/less/greater`；
- `compare_partial_order_fallback(E,F)`：要 `E==F`、`E<F`、`F<E` 三个都能用 → `E==F ? equivalent : E<F ? less : F<E ? greater : unordered`（**这是唯一能表达 unordered 的 fallback**）。
它们只在**显式调用**时启用；`<=>` 的自生成规则**不会**自动把老式 `<`/`==` 当作 strong_order（实测 `std::partial_order(NoSixWay{1},NoSixWay{2})` 编译期 no match）。

## 四、实验：C 的两态布尔/整数怎么把三态压扁（本机实测 outputs.txt）

| # | 实验 | 实测输出（原样） | 两态丢掉了什么 |
|---|---|---|---|
| E1 | 指针：`std::strong_order(&a,&b)` 按地址给全序 | pointers sorted by address: `c b a`；`strong_order(&a,&b)==greater`（a=0x7fffd58773ec, b=0x7fffd58773e8） | 指针的 `<` 只在同数组内有意义（P0515R3 §2.2.3 p.14 选 strong_ordering 按地址），strong_order 把它规范化成可用的全序 |
| E2 | -0.0 与 +0.0 | `weak_order(-0.0,+0.0)==equivalent` true；`strong_order(-0.0,+0.0)==less` true；老的 `-0.0<+0.0`=false、`-0.0==+0.0`=true | 两态把 −0.0 和 +0.0 当同一个值；strong_order 按 IEEE totalOrder 区分（weak 不区分） |
| E3 | NaN | `nan==nan` false、`nan<1` false、`1<nan` false；`partial_order(1.0,nan)==unordered` true；`weak_order(pnan,1.0)==greater` true；`strong_order(nnan,1.0)==less` true | bool 三问全 false，**无法区分「相等」「小于」「不可比」**；partial_order 的第四态 unordered 才说出来 |
| E4 | `strcmp` 的 int 有符号，bool 没有 | strcmp("ab","ac")=-1, ("ac","ab")=1, ("ab","ab")=0；转 bool：true / false / false | `(a<b)` 对「相等」和「大于」都是 false —— C 的 strcmp 三态语义一进 bool 就掉了一态 |
| E5 | 整型提升陷阱 | `-1 < i`（unsigned i=1）= false | 两态运算符做隐式转换（P0515R3 §2.2.3 p.14 专门举了同一个例子 `unsigned int i=1; return -1 < i; // returns false`）；`<=>` 对算术类型做 usual arithmetic conversions 但 **strong_ordering 不再靠符号位猜** |
| E6 | partial_ordering 的四态 | `partial_ordering::unordered == 0` 是 **false**；`unordered == less` false、`unordered == greater` false | 说明 unordered 是独立的第 4 个值，不是「等于 0」 |

## 五、为什么「报了编译错」比「返回 false」好（nick 的问题）

- `std::partial_order(NoSixWay{1}, NoSixWay{2})` 是 **编译期** `error: no match for call to '(const std::__compare::_Partial_order) (NoSixWay, NoSixWay)' / constraints not satisfied`（实测，见 findings/2026-12-28/compare-family-rewrite/reject/compile-errors.txt）。
- C 的 `bool operator<` 没实现就编译不过（这点 C++17 也一样），但**实现后返回 bool** 就会把「不可比」混进 false；
  更糟的是 C 里 `strcmp` 返回 int、`memcmp` 返回 int，两套约定（<0/=0/>0）；C++20 用**类型**把约定钉死：`<cmp>_ordering` 只和 0 比（且可转成类型），
  `<=>` 的返回类型就告诉你这个类型的序种类，`three_way_comparable`/`partially-ordered-with` 在编译期把「没实现」挡掉。
- 这就是「存在意义」：**把「比较的语义种类」和「是否可比较」这两件事从运行期的 lucky false 提前到编译期的约束 + 类型标记**。

## 六、写给谁看 / 它防止了什么（一句话）

- 写给：以为 `a < b` 返回 false 就是「a 不比 b 小」的人；以为「写六个操作符就是 partial order」的人。
- 防止：①把「不可比」当 false 继续算（NaN 的 sort 假有序）；②以为未实现比较会静默返回 false；
  ③把 `<<=>>` 返回的类别当「随便一个数字」；④把弱序/强序/偏序当同义词（-0.0/+0.0 和 NaN 三处最能说明）。

## 七、ISO646 实测小结

- 可用（`<iso646.h>` 或直接 C++ 内建）：`and and_eq bitand bitor compl not not_eq or or_eq xor xor_eq`；
- 不存在：关系运算符的文字别名。实测 `a lt b` → `error: expected ')' before 'lt'`（iso646_lt.cpp）；
- 所以「named comparison」的名字里 `is_lt/is_gt` 是**函数名**，不是 token 替代；它们的输入是 `<=>` 的结果对象。
