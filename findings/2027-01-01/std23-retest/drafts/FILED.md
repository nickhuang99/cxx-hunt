# Q1→Q13 待发队列提交记录（2027-01-01 07:50 CST / 2026-12-31 23:50Z，解禁后）

| # | issue | 根因（简） | 版本/rc | godbolt |
|---|---|---|---|---|
| Q1 | #2413 | using-directive 引入名为 `string` 的函数模板 → ICE signal 11 | 0.5.8/0.5.9/0.5.10 rc=4；gcc/clang rc=0 | https://godbolt.org/z/6jvP3cMeq |
| Q3 | #2414 | formatter_wrapper 派生态 + 转换函数模板 → 选 F::operator() | 全 rc=1；gcc/clang 0 | https://godbolt.org/z/rfs7Yqbj5 |
| Q4 | #2415 | alias-template 声明 vs `typename promote<T>::type` 被当两个函数模板（ambiguous） | 全 rc=1；0 | https://godbolt.org/z/8eochf8fv |
| Q5 | #2416 | `store_at = decltype(f<J>(...))` 成员别名模板 → no matching member function | 全 rc=1；0 | https://godbolt.org/z/hasc9rso5 |
| Q6 | #2417 | `using std::fabs;` 下 ADL 精确匹配被 std::fabs(double) 抢先 | 全 rc=1；0 | https://godbolt.org/z/4nobcjxPr |
| Q7 | #2418 | `using a::f; using b::f;` 再 `using x3::f;` 只留第二个重载 | 全 rc=1；0 | https://godbolt.org/z/cfbvz4KcK |
| Q9 | #2419 | `(S<4>::f)(1, 2)` 加括号的模板类静态成员重载调用 | 全 rc=1；0 | https://godbolt.org/z/o7PE8xcjW |
| Q10 | #2420 | friend 函数模板 friend 说明符不在开头 → 非友元 | 全 rc=1；0 | https://godbolt.org/z/61rx7W1cM |
| Q12 | #2421 | `decltype(std::bind(..))::result_type` 解析错且 bind 返回类型无 result_type | 全 rc=1；0 | https://godbolt.org/z/d3cdxoxT1 |

## 落选与改稿（实测）
- **Q13 不发（撤回）**：`using q = D(const T&);` 在 `A<D T::*>` 里的最小复现，gcc 16.2.0 rc=1、clang 22.1.8 rc=1、ftlc 0.5.8/9/10 rc=1（三家一致拒绝：`function returning a function` / `a function cannot return a function`），不构成差异。原稿「gcc/clang accept」是错的（无实测支撑）。Boost.CallableTraits `pmd.hpp:33` 在 ftlc 上报同名错误属真（class_of.cpp / r1.cpp：gcc/clang 0、ftlc 1），但那是 Boost 头里的 `D(invoke_type)` 组合语境，尚未别出一个三家分化的自包含最小复现 → 归既有 #2025 家族观察，不单开。
- **Q1 改稿**：原稿以 Boost.Parser 2 行复现为中心；实测发现根因更小——`namespace lib { template<class T> int string(T); } using namespace lib; string("a");` 3 行即 ICE（信号 11，0.5.8/9/10），且只对名字 `string`/`wstring`/`u8string`/`u16string`/`u32string`/`u8string_view` 触发；`f`/`basic_string`/`to_string` 不触发；`using lib::string;` 与 `lib::string("a")` 不触发。正文已改为最小复现 3 行，Boost.Parser 降为 real-world hit，godbolt 换 https://godbolt.org/z/6jvP3cMeq 。
- **Q10 改稿**：原稿的最小复现写的是 `template<class K2> friend int f(...)`（该形式 ftlc=0，不是 bug），实测 bugs 的方向是 `template<class K2> int friend f(...)`（specifier 在返回类型之后）→ ftlc rc=1 `'v' is a private member of 'C<int>'`，gcc/clang rc=0；正文对照表已重写并补 dedup，godbolt 换 https://godbolt.org/z/61rx7W1cM 。
- Q3/Q4/Q5/Q6/Q7/Q9/Q12 的最小复现经 HP 独立复跑（ftlc 0.5.10、gcc 16.2.0、clang 22.1.8 三方 rc 与草稿一致），并各补 Dedup 段。

## 合规
- 9 条正文 Flags 均为 `-std=c++23 -O0`；9/9 正文内 Compiler Explorer 短链已回读确认；9/9 带 Dedup 段。
- 提交时间 2026-12-31T23:47–23:50Z（解禁 2026-12-31T14:15:06Z 之后）；均 HTTP 201。
