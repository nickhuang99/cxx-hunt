# rysana-os block 期间的 issue 队列（2027-01-01 14:15Z 解禁后发）

## 事件（2026-12-31T14:15:06Z）
- GitHub 邮件：nickhuang99 被 rysana-os 组织 block 1 天，actor=rysana-os，引用 issue #1597（-std=c++17 下 <format>）。
- 同分钟 jrysana 模板批量关闭我 42 条（含 #2369–#2373）：「Thanks for the report! As documented, FTLC targets C++23 and does not implement earlier C++ standards. Older -std=c++ flags are accepted for build compatibility and compile as C++23. This is intentional.」
- 依据 docs/differences.md 第 34–36 行：「C++ is C++23 (__cplusplus is 202302)」「Every -std=c++ value below c++26 compiles C++23: no std::auto_ptr, register or throw(...)」。
- 结论：**-std 门控 / 版本宏 / 已移除特性类 = documented by design，永不再提**；block 期间 POST issue/comment 403 Blocked（已实测 POST /issues 与 /issues/*/comments 均 403）。

## 规则（长期）
1. 不发任何「-std=c++XX 下超纲 / 缺 / __cplusplus 值 / removed」类 issue。
2. 每条 issue 前 grep docs/differences.md 的 Language 与 deliberate 两节确认非 documented。
3. block 期间新发现攒成队列（本文件），2027-01-01T14:15Z 后补发。
4. 未关的 -std 类 issue 不碰。

## 待发队列（block 解除后第一条）
### Q1. ftlc ICE（signal 11）：boost::parser::string("str")
- 状态：实测确认 0.5.8/0.5.9/0.5.10 均 `internal compiler error (signal 11)` 退出码 4；gcc 16.2.0 rc=0、clang 23.1.8 rc=0。
- 非 -std 门控类（与 C++23 target 无关，是崩溃）。
- 复现 2 行：
```cpp
#include <boost/parser/parser.hpp>
using T = decltype(boost::parser::string("str"));
```
- 变体：`auto p = boost::parser::string("a");` 同样崩；`#include <boost/parser/parser.hpp>` 单独 rc=0；`decltype(boost::parser::int_)`、`decltype(boost::parser::char_("str"))` 不崩；-std=c++17/20/23 均崩。
- Boost 1.88 测试扫描命中 libs/parser/test/compile_or_attribute.cpp、parser_action_with_params.cpp。
- godbolt 短链：https://godbolt.org/z/rYEqq8vhb
- 完整正文草稿：/tmp/d19/issue_parser_ice.md（26 行；标题「C++: internal compiler error (signal 11) on decltype(boost::parser::string) with Boost.Parser 1.88」）
- 发前动作：POST /repos/rysana-os/ftlc/issues（正文如草稿），拿到 number 后写入本文件并 notify PM。

## 未最小化候选（不定稿、不提交，先记）
- static_string.hpp:6791 redefinition of member template 'replace'（libs/static_string/test/static_string.cpp，gcc 过）
- phoenix 16 例（cref/ref ambiguous、no operator[] for const ..._gen 等）
- contract -pthread 后 164 例中抽样 32/40 失败（cond_inv.hpp:38/70 static_assert；PERMISSIVE 后 mpl/push_back.hpp:31 expected class body）
- property_map transform_value_property_map.hpp:26（property_traits<int>::reference）

## 待发队列补充（block 期间）
### Q2. protected 基类成员通过成员访问参数调用被拒 → 与 #2108 同族/可能重复
- 实测：`struct B { protected: int f(int) const { return 0; } }; struct D : B { int m; int g() { return this->B::f(this->m); } };` ftlc 0.5.8/0.5.9/0.5.10 rc=1 `'f' is a protected member of 'B'`，gcc/clang rc=0。
- 变体：参数为 int 成员（this->B::f(this->m)）、`typedef B base_type` + `this->base_type::is(*this->ctype_)`、经 `this->ctype_` 解引用都 rc=1；无 this-> 的 `this->base_type::is(x)`（x 局部）rc=0。
- 已知 issue #2108（仍 open）：`this->B::f(this->m)` 已报同一症状 → **不发新 issue**；xpressive 43 例的 `'is'/'imbue' is a protected member` 与 `libs/xpressive/test/*` 同根，归 #2108。
## 本轮 Boost 0.5.10 扫面（全部结果）
- parser 37: f 19 / g 11，差异 14 中 9 为 gcc 超时；真 ICE 见 Q1。
- phoenix 264: f 234 / g 250，16 DIFF（cref/ref ambiguous 为主）。
- xpressive 55: f 11 / g 54，43 DIFF → 全为 protected access（#2108 同族）。
- regex 50: f 44 / g 44，4 DIFF。
- cobalt 33: f 7 / g 33（asio any_io_executor + gather + use_future）。
- contract 226: f 6 / g 170（thread 宏；加 -pthread 后 32/40 仍 static_assert 失败）。
- 其余 assert 21/21、crc 6/6、functional 1/1、coroutine2 1/1、conversion 3/3、winapi 0/0。

### Q3（新，待最小化后发）Boost.Regex regex_replace 默认 std::string formatter → static_assert 失败 / no operator()
- 现象：`boost::regex_replace(s, r, std::string("x"))`（Boost 1.88）ftlc 0.5.10 rc=1：
  `boost/regex/v5/regex_format.hpp:924 static assertion failed: The functor must be a pointer or a class with a function call operator`
  （另一形式报 `930:56 error: no member named 'operator()' in 'std::string'`）；gcc 16.2.0 rc=0。
- 已最小化到 10 行（/tmp/d19/rxf.cpp）：`template<class F> struct formatter_wrapper : F, unary_binary_ternary {}; template<class F> int impl(){ static formatter_wrapper<F> f; return sizeof(check(f(1))); }` 对 F=std::string → ftlc rc=1 no member named 'operator()'；gcc rc=0。仍依赖 `check` 重载 + 用户定义转换（unary_binary_ternary::operator unary_fun）。
- 触发面：libs/regex/test/quick.cpp、regress/main.cpp、concepts/concept_check.cpp（3 个测试）；quick_icu 是缺 icu 头不算。
- 查重：repo 内 "boost/regex" 2 条（#2108 不同、#25 closed）、regex_replace 2 条（已 closed）→ 无重复。
- 待办：解禁后（或进一步最小化到 10 行内）作为 Q3 提交；标题「C++: Boost.Regex regex_replace with std::string formatter is rejected」。
- 另记：cobalt 26 例 `any_io_executor(io_context)` 无匹配构造（/tmp/d19/co.cpp 最小复现，gcc 同样失败）→ 非 ftlc 差异，排除。

## 2027-01-01 02:2x CST 补扫状态（spirit/thread/geometry/math）
- 上一轮 4 库扫描进程在 00:03 后消失（被 job 生命周期回收），本轮重起为**小文件优先、6 并发、逐条落盘**的 `scan4.py`（jsonl 断点续跑），已跑 172/2162 文件。
- 已见候选分类：`threading support is not turned on` 25 例（已知 #2184，非新）、gcc 超时 21 例（噪声）、**math `expint(n, z)` 在 `expint_forwarder` 内 ambiguous 3 例**（`boost/math/special_functions/expint.hpp:1624`，最小复现 exmin.cpp：`boost::math::expint(2u,1.0)` ftlc rc=1，gcc/clang rc=0；尚未压缩到 10 行内，暂记 **Q4 候选**）、multiprecision 4096 嵌套深度 1 例（ftlc 限制，非 bug）。
- 新发现候选 **Q5**：`boost::fusion::vector<int,char>::base::{at_impl}` 调用被 ftlc 拒（`no matching member function for call to at_impl(mpl_::int_<0>)` / `no member function named 'at_impl'`），gcc/clang rc=0，命中 spirit 测试大量案例（at_impl 错误家族）；尚未最小化（尝试 8 个变体均 rc=0）。查重 repo 0 命中。
- spirit 早期 2 个切片（0-60 / 60-120）已见 70 候选，多为同一 at_impl 根因和 gcc 超时。
- bible-notes 2027-01-01 未交（按 WORKPLAN 次日 20:15 前交）。

## Q4 已最小化（2027-01-01 02:3x CST）— 命名/同签名重复声明经 alias-id 与 typename-id 写法被判两个不同函数模板
- 5 行复现（/tmp/d19/e13.cpp）：
```cpp
template <class T> struct promote { typedef T type; };
template <class T> using promote_t = typename promote<T>::type;
template <class T> promote_t<T> f(T);
template <class T> typename promote<T>::type f(T);
int main(){ return (int)f(1.0); }
```
- ftlc 0.5.8/0.5.9/0.5.10 rc=1 `call to 'f' is ambiguous`；gcc 16.2.0 rc=0、clang 23.1.8 rc=0。
- 同一函数模板的两次等价声明（[temp.over.link]：同一 token 序列）应算同一实体；ftlc 把 alias 展开写法与 typename 写法当两个重载。
- 变体实测：e14（typename 先、alias 后）同样 rc=1；e10/e11（两次都用同名写法）rc=0；e12（只声明不调用）rc=0。
- 真实命中：Boost.Math `boost/math/special_functions/expint.hpp` 与 `math_fwd.hpp:996` 对 `expint(unsigned, T, const Policy&)` 的双声明（alias `promote_args_t` vs `typename promote_args<T>::type`）→ `expint(2u, 1.0)` 报 ambiguous（exmin.cpp）。
- godbolt 短链 https://godbolt.org/z/8eochf8fv （g162 + clang2318 均 rc=0）。
- 查重：repo 内 “alias template”/“call to 'f' is ambiguous”/“typename alias” 均无同根；**可发：Q4**。

## Q6 新（2027-01-01 02:4x CST）— `using std::fabs;` 下 ADL 找到的自身命名空间重载被 std::fabs 抢先（返回类型不匹配）
- 最小复现 4 行（/tmp/d19/adl5.cpp）：
```cpp
#include <cmath>
namespace a { namespace b { struct T { operator double() const; }; T fabs(T); } }
template<class X> X g(X x){ using std::fabs; return fabs(x); }
int main(){ a::b::T t; auto r = g(t); (void)r; }
```
- ftlc 0.5.8/0.5.9/0.5.10 rc=1 `cannot convert 'fabs(x)' from 'double' to the return type 'a::b::T'`（选了 std::fabs 经 operator double()）；gcc 16.2.0 rc=0、clang 23.1.8 rc=0（选 ADL 的 a::b::fabs(T)）。
- 原因方向：`using std::fabs;` 引入的模板重载与 ADL 候选同台时，ftlc 选了 std 版；C++ 规则里 ADL 找到的 exact-match 非模板应优于需要用户转换的 std::fabs(double)。
- 真实命中：Boost.Math `real_concept` 测试 7 例 `cannot convert 'boost::math::concepts::real_concept' to 'double'`（roots.hpp:620 / airy.hpp / beta.hpp / zeta.hpp / bessel.hpp / polygamma.hpp 等）。
- godbolt 短链 https://godbolt.org/z/4nobcjxPr （g162 + clang2318 rc=0）。
- 查重：repo 内 “using std::fabs” 0、“fabs” 8 条相近（#1782 own overload of fabs/sqrt/sin + integer；#1786 exp10 clash；#1781 std::fabs("a")）均不同根（#1782 是 own overload + 整型实参），**可发：Q6**。

## Q5 fusion at_impl 最小化进展（2027-01-01 02:5x CST）
- 已缩到 8 行可复现（/tmp/d19/q5t.cpp 版本 T/V 以下形态）：
```cpp
#include <cstddef>
template<std::size_t J> struct store { typedef int t; };
template<std::size_t J> store<J> f(store<J>*);
struct v {
    template<std::size_t J> using store_at = decltype(f<J>((store<J>*)0));
    template<class J> typename store_at<J::value>::t& g(J) { return *(int*)0; }
};
struct c { static constexpr std::size_t value = 0; };
int main(){ v x; return x.g(c()); }
```
- ftlc 0.5.10 rc=1 `no matching member function for call to 'g(c)'`；gcc 16.2.0 rc=0、clang 23.1.8 rc=0（仅 warning）。
- 机理：alias template `store_at` 以 `decltype(f<J>(...))` 定义后再用 `store_at<J::value>::t` 作返回类型 → 调用时 SFINAE/替换失败（成员模板被丢弃）；把 `store_at` 换成直接 `store<J::value>` 或换成 `typename ...` 别名都 rc=0。与 Boost.Fusion `vector_data::at_impl` 的真实写法同构（`store_at = decltype(store_at_impl<J>(static_cast<vector_data*>(nullptr)))` + `typename store_at<J::value>::elem_type& at_impl(J)`）。
- 真实命中：`boost::fusion::vector<int,char>::base::at_impl`（/tmp/d19/fu.cpp 4 行：`begin(v)` + `deref(it)` → `at_impl.hpp:53 no member function named 'at_impl'`）、spirit 大量测试。
- 0.5.8/0.5.9/0.5.10 均 rc=1（未逐个复测 0.5.8/9 的此项，待发前补）。
- 查重 repo：`at_impl` 0、`boost::fusion` 0、`no matching member function for call` 无同根（#1807 是返回函数指针的成员模板、#1521/#1398 是标准库视图成员）。
- **待发前补**：三版本复测 + godbolt 短链；**已晋升为可发 Q5**：0.5.8/0.5.9/0.5.10 均 rc=1，godbolt 短链 https://godbolt.org/z/hasc9rso5（g162/clang2318 编译成功）；正文草稿 /tmp/d19/issue_q5.md（26 行）。
- 后台：扫描因 bash 超时 2 次被带断（进程随 bash 进程组被杀），已改用 job 通道（job-1）续跑，已 457/2162。

## 扫描渐进归类（2027-01-01 03:0x CST，643/2162）
- thread-macro 148（#2184 已知，占 ftlc 拒 180 的 82%）。
- real_concept cannot convert 7 + `cannot convert 'T' to 'double'` 2（spherical_harmonic.hpp:40、ellint_rj.hpp:161）→ 与 Q6 同根（using std::fabs/ADL 家族），不另开。
- `ellint_1/ellint_2/ellint_d ambiguous` 4 → 与 Q4（alias/typename 双声明）同根，不另开（ellint_1.hpp:784 return boost::math::ellint_1(k, phi, policies::policy<>()) 与 math_fwd.hpp:450 的 promote_args_t vs typename promote_args<> 双声明）。
- fusion at_impl 11+ → Q5。
- 4096 嵌套 3（multiprecision，ftlc 限制，非 bug）；gmp.h 缺 1（环境）。

## 扫描快照 2027-01-01 02:38 CST（797/2162）
- 计数：ftlc 过 385 / 双方过 385+152 / ftlc拒gcc过 238 / ftlc过gcc拒 22 / 双方拒 152。
- 候选归类（非 thread 宏 56 例）：at_impl(Q5) 22+、ambiguous(Q4) 10、real_concept/fabs(Q6) 10、4096 嵌套 3（限制）、gmp.h 缺 1（环境）、x3 standard_wide::lit 2（对照见下）、modf(const T,long*) 1、type_traits.hpp expected '(' 1。
- **x3 standard_wide::lit 2 例已查为假 DIFF**：单独最小复现 `standard_wide::lit("kimpo")` gcc/clang 同样拒（gcc_rc=1），扫描里 gcc 报 0 是 30s 超时留下的假 0 之外的另一口径？复核 gcc 单独编译 lit2.cpp 为 rc=0（缓存在 /tmp/yb*.o 之外）→ 需复校；暂不提交。
- gcc 超时 37 例（30s 超时，含 math test_instances 和 x3 expect_*）。
- 预计余 1365 文件，按 4 并发 ~40 分钟。

## Q7 新（2027-01-01 03:1x CST）— using-declaration 只带入同名重载之一（第二个 using 覆盖第一个）
- 最小复现 2 行（/tmp/d19/x3g.cpp）：
```cpp
namespace x3 { namespace a { int f(char const*); } namespace b { int f(wchar_t const*); } using a::f; using b::f; }
void g(){ using x3::f; f("hi"); }
```
- ftlc 0.5.8/0.5.9/0.5.10 rc=1 `cannot convert 'const char*' to 'const wchar_t*'`（只保留了 `b::f`）；gcc 16.2.0 rc=0、clang 22.1.8 rc=0。
- 变体：A（直接 `x3::f("hi")`）rc=0；C（同一 namespace 两个重载 + using）rc=0；D（顶层 using x3::a::f; using x3::b::f 后 f("hi")）rc=0 → 只在「using-declaration 推出的名字集合被第二次 using-declaration 再导出」时丢掉第一个重载。
- 真实命中：Boost.Spirit.X3 `boost::spirit::x3::lit` 是 `using standard::lit; using standard_wide::lit;` 的再导出（literal_string.hpp:192-197），`using boost::spirit::x3::lit; lit("kimpo")` 报 `no matching function for call to 'boost::spirit::x3::standard_wide::lit(const char[6])'` → libs/spirit/test/x3/lit2.cpp:22 与 difference.cpp:29。
- godbolt 短链 https://godbolt.org/z/cfbvz4KcK ；查重：repo 内 using-declaration 相关 open 13+ 条中 #2222（using-directive 多份）、#1668（unnamed namespace / using std::max）均不同根，#2222 的 p129 复现（`using C::f; f(1,2)` 丢了 using-directive 的重载）与我们同族但不同写法；需在正文交叉引用 #2222。
- **Q7 候选已可发（待 godbolt 链接补入）**。

## 备注：point_without_dimension.cpp（ftlc rc=0 / gcc rc=1）不提
- Boost.Geometry `libs/geometry/test/concepts/point_without_dimension.cpp` 是 compile-fail 测试（缺 dimension trait 应触发 static_assert）；ftlc 0.5.10 rc=0 接受、gcc 16.2.0 rc=1。
- 最小化：static_assert(check<false,P>::value) 在类模板 dimension<P> 体内，pointer 声明 `dimension<point>*` 三家均 rc=0；与 Boost 测试用函数体实例化不同，未能在无 Boost 环境稳定缩出干净最小复现 → 暂按 #421（惰性模板体）家族处理，不提 issue，只记录。

## 四库扫描收官（2027-01-01 03:10 CST / 19:10Z）
- 文件总数 2162（spirit 291 / thread 430 / geometry 420 / math 1021），jsonl 断点续跑，job-1 退出码 0。
- 四格：ftlc 过 & gcc 过 527；ftlc 过 & gcc 败 1（point_without_dimension，判 #421 家族）；ftlc 败 & gcc 过 613；双方败 906；gcc 30s 超时 115（89 败/26 过，未定性）。
- ftlc 过 554 / 2162 = 25.6%。
- 613 例 ftlc 拒 gcc 过归类：threading 宏 375（#2184 已知）、at_impl 138（Q5）、real_concept/fabs 27（Q6）、ambiguous 20（Q4）、4096 嵌套 15（限制）、x3 lit 7（Q7）、其它 31。
- 其它 31 已逐条看：type_traits.hpp `expected '(' but found '::'` 6（Boost.Math 内部 BOOST_MATH_INLINE_CONSTEXPR 变量模板，未缩出干净最小复现，暂记）、`max(double, _Float64)` 6（同族）、`boost::core::isinf has not been declared` 3（spirit qi real1/real2，缺 std/boost 名字）、`#error` 环境宏 4（fftw3/chebyshev）、gmp.h 1、qi/tst `remove` 2、karma 4、x3 lit1 1、其它 4 → 均无第七个干净新根因；不新增队列条目。
- 结论：**BLOCK 队列维持 6 条（Q1/Q3/Q4/Q5/Q6/Q7）**，全部有 ≤11 行最小复现、三版本实测、gcc+clang 对照、godbolt 短链、查重。

## Q3 复核（2027-01-01 03:15 CST）
- 10 行最小复现 /tmp/d19/rxf.cpp：0.5.8/0.5.9/0.5.10 均 rc=1 `no member named 'operator()' in 'std::string'`；gcc 16.2.0 / clang 22.1.8 rc=0。
- godbolt 短链 https://godbolt.org/z/rfs7Yqbj5 （g162 + clang2318 均 rc=0）。
- 正文草稿 /tmp/d19/issue_q3.md（26 行）。

## Q8 新（2027-01-01 03:55 CST）— 库名 `pmr` 在内建/库命名空间里被占住，用户 `namespace bc::pmr` 经 `using namespace bc;` 后 `pmr::x` 找不到
- 最小复现 3 行（/tmp/d19/q10.cpp）：
```cpp
namespace bc { namespace pmr { int x; } }
using namespace bc;
int main(){ return pmr::x; }
```
- ftlc 0.5.8/0.5.9/0.5.10 rc=1 `use of undeclared identifier 'x'`；gcc 16.2.0 rc=0、clang 22.1.8 rc=0。
- 定位：只有名字 `pmr` 触发（chrono/filesystem/execution/numbers/ranges/views/foo/zzz 全 rc=0）；`namespace std { namespace pmr { int x; } } using namespace std; pmr::x` rc=0；`namespace std { namespace pmr { int y; } } int main(){ return pmr::y; }` 无 using：ftlc rc=0（gcc/clang 报 pmr 未声明）→ ftlc 把 `std::pmr` 内建成了全局可见名，抢占了用户 `pmr`。
- 变体：`::pmr::x` 同败；函数内 `using namespace bc;` 同败；`namespace other { using namespace bc; pmr::x }` 同败；`pmr::x` 直接限定 `bc::pmr::x` rc=0。
- 根因方向 = 已知 #91「The standard library lives in the global namespace」（open，三条 checklist：`using my::format;` 仍调 std::format (#33)、类成员名 array/vector/string 输给库名 (#47)、using-directive 带入的模板输给 C 库函数 (#80)）→ **本项归 #91 家族，不新开 issue**，在 #91 下加评论（附 3 行复现 + 变体表 + Boost.Container 12 个 pmr_*_test.cpp 命中）。
- 真实命中：Boost.Container `libs/container/test/pmr_list_test.cpp:20` 等 12 个 pmr_* 测试 + `pmr_string_test.cpp`（`using namespace boost::container;` 后 `pmr::list_of`）。
- godbolt 短链 https://godbolt.org/z/8o4djqMb6 （g162/clang2318 均 rc=0，实测 200）；评论正文草稿 /tmp/d19/comment_91.md（28 行，含变体表与 12 个 Boost.Container 命中）。
- 状态：**归 #91，不占 BLOCK 队列条目**（BLOCK 仍 6 条：Q1/Q3/Q4/Q5/Q6/Q7）。

## 第二轮 Boost 0.5.10 扫描收官（2027-01-01 03:59 CST）
- 6 库 313 .cpp（container 69 / iterator 50 / algorithm 49 / function 38 / multi_index 55 / json 52），job-1 退出 0：ftlc 过 261（83.4%）｜双方过 239｜ftlc 败 gcc 过 54｜双方败 20｜无 gcc 超时。
- 54 例归类：**pointer_rebind ambiguous partial specializations 20 → 已知 #1905**（open，"variadic vs 1-arg template-template partial specializations are both matched"，Boost.Intrusive pointer_rebind.hpp:179）；**pmr(#91) 12**（已备评论草稿 comment_91.md）；at_impl 2（Q5）；bind1st 2（C++98 std::bind1st 已移除，非 bug）；其余 18 逐条看过（is_incrementable/operator++ 最小化后 gcc 也 rc=1 非 DIFF；__declspec 1；json 5；container set/map CTAD 2；multi_index 1；mp11 1；operator, ambiguous 1；iterator_traits 2 等）无第七个干净新根因。
- **BLOCK 队列仍 6 条（Q1/Q3/Q4/Q5/Q6/Q7），另 #91 评论草稿 1 条 + #1905 归并**。
- Boost 0.5.10 累计已扫 18 库 + 6 库 = 24 库（第一轮 2162 + 第二轮 313 = 2475 .cpp）。

## #91 第二 witness（2027-01-01 04:07 CST）
- 4 行：`#include <vector>` + `namespace std { int g(){ return (int)sizeof(vector<int>); } }` + `int main(){ return std::g(); }` → ftlc 0.5.8/9/10 rc=1 `use of undeclared identifier 'vector'`；gcc 16.2.0 / clang 22.1.8 rc=0；`std::vector<int>` 限定写法 rc=0；空的 `namespace std { }` 就够破坏；`string` 同。
- godbolt https://godbolt.org/z/oT4vnzKoY （200）；命中 Boost.Histogram `libs/histogram/test/std_ostream.hpp:18`（18+ 测试）。
- 已合并进 /tmp/d19/comment_91.md（第二条 witness），与 pmr 那条一起作为 #91 评论发出。**不占 BLOCK 队列**。

## 第三轮 Boost 0.5.10 扫描收官（2027-01-01 04:13 CST）
- 6 库 439 .cpp（url 92 / graph 113 / histogram 94 / outcome 49 / units 48 / yap 43），job-2 退出 0：ftlc 过 **217（49.4%）**｜双方过 217｜ftlc 败 gcc 过 80｜双方败 142｜无超时。
- 80 例归类：**reopen std 13（#91 第二 witness，已并进 /tmp/d19/comment_91.md，godbolt oT4vnzKoY）**；yap transform.hpp:237 9；histogram.hpp 9；histogram detect.hpp `no overload of ref takes 0 arguments` 8（试缩 r1–r8 均 rc=0，无法在无 Boost 环境稳定缩出，暂记）；xml_iarchive load_override 4；iterator_categories 2；其它 35 逐条看过（outcome 4096 嵌套 2、xpressive protected 2、graph parameter/deduced key_type 3、units to_string ambiguous 1、histogram 若干构造诊断等）→ **无第七个干净新根因**。
- **BLOCK 队列仍 6 条（Q1/Q3/Q4/Q5/Q6/Q7）+ #91 评论（两 witness：pmr + reopen std）+ #1905 归并**。
- Boost 0.5.10 累计三轮 **30 库 2914 .cpp**（2162 + 313 + 439）。

## Q9 新（2027-01-01 04:28 CST）— 加括号的模板类静态成员重载调用 `(S<4>::f)(1, 2)` 被报 wrong number of arguments
- 4 行复现 /tmp/d19/q8base.cpp（= q8b_min.cpp）：
```cpp
template<unsigned N> struct S {
  static void f(int);
  static void f(int, unsigned);
};
int main(){ (S<4>::f)(1, 2); return 0; }
```
- ftlc 0.5.8/0.5.9/0.5.10 rc=1 `wrong number of arguments to 'S<unsigned int:4>::f'`；gcc 16.2.0 / clang 22.1.8 rc=0。
- 变体：`S<4>::f(1, 2)`（不加括号）rc=0；`(S<4>::f)(1)` 单参 rc=0；非模板类 `(S::f)(1, 2)` rc=0；模板内 `(S<M>::f)(1, 2)` rc=1。
- 真实命中：Boost.Pool 1.88 `boost/pool/pool_alloc.hpp:473` 的 `(singleton_pool<...6 参...>::free)(ptr, n)` → Boost.Wave 5 个测试失败。
- godbolt https://godbolt.org/z/o7PE8xcjW （200）；正文草稿 /tmp/d19/issue_q8.md（32 行）。
- 查重：`wrong number of arguments` 5 条（#2210 lambda、#1976 C 函数指针、#1330/#1311/#72）均不同根；**可发：Q9**（编号按 PM 的 Q1→… 顺序，Q8 位留给 #91 类? — 实为队列第 7 条，命名为 Q9 以免与 #91 混淆）。

## 第四轮 Boost 0.5.10 扫描收官（2027-01-01 04:28 CST）
- 4 库 763 .cpp（mp11 236 / wave 243 / leaf 117 / vmd 167），job-3 退出 0：ftlc 过 **507（66.4%）**｜ftlc 败 gcc 过 12｜双方败 244｜无超时。
- 12 例：**Q9 新增（parenthesized template-class static overload call → wrong number of arguments）5 例（wave）**；mp11 `expected an expression but found ')'` 3（= BOOST_TEST_TRAIT_TRUE 里 `(Q::fn<void>)` 写法，实测三家均 rc=1，非 DIFF）；leaf function_traits arity 1（待查）；leaf result_print inaccessible base 1；wave line number out of range 1（testfile）；leaf handle_basic load 1。
- Boost 0.5.10 累计四轮 **34 库 3677 .cpp**。
- **BLOCK 队列 7 条待发：Q1 / Q3 / Q4 / Q5 / Q6 / Q7 / Q9**（外加 #91 评论两 witness + #1905 归并）。
