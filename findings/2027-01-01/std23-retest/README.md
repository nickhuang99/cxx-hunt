# 94 条低 std open issue 的 c++23 复测（2027-01-01 04:4x CST）

输入：`findings/2027-01-01/below23.tsv`（PM 的 94 条清单：number/primary_std/also23/created/title；源 https://www.staroceans.com/host/2027-01-01/below23.tsv）。
方法：从每条 issue 正文取最长含 `main` 的 cpp 代码块 → `ftlc 0.5.10 x64-linux -std=c++23 -O0 -c` 与 `g++ 16.2.0 -std=c++23 -O0 -c` 各跑一次。
数据：`below23-cpp23-retest.tsv`（94 行，number/primary_std/ftlc_cpp23/gcc_cpp23/class/note/title）。

## 结果（94/94 实测）
| class | 条数 | 含义 |
|---|---|---|
| accepts（ftlc 0, gcc 1） | 66 | 是「早期标准放宽」设计范围（docs/differences.md），**不发** |
| reject（ftlc 1, gcc 0） | 16 | c++23 下同样复现，是真正 reject 型缺陷；解禁后可在原 issue 回帖补 c++23 复现 |
| both fail | 6 | 抽取的代码块两端都失败（块不含完整上下文或负例），不动 |
| both ok | 6 | c++23 下已不复现（更早标准才有的行为），只内部记，不发 |

## 16 条 reject 型（c++23 复现）
1885, 1884, 1883, 1830 (c++20) · 1635 (c++20) · 1618 (c++11) · 1578 (c++17) · 1485 (c++11) · 1390, 1389 (c++20) · 1374, 1372, 1370, 1369, 1364 (c++17) · 1302 (c++20)

注：其中 1578 / 1374 是 <cmath> 特函数重载（旧根因），其余各按原 issue 处理；本清单只做复测记录，**不改 issue、不发新 issue**（block 未解）。

## 本轮新发现（Boost 第五轮 6 库扫描，见下）
- Q10 新根因（候选第 8 条）：friend 函数模板的 friend 说明符顺序 —— `template<class K2> int friend f(...)` 是友元，`friend int f(...)` 不是；3 版本 ftlc 全 rc=1，gcc 16.2 / clang 22.1.8 rc=0；命中 Boost.Unordered 1.88 concurrent_node_set.hpp:50（5 个 unordered 测试 + 7 cfoa 测试失败）；godbolt https://godbolt.org/z/r3K8K95Wb ；草稿 drafts/issue_q10.md。
- Q1 复核：`using namespace boost::parser; auto p = string("a");` 3 行确在 0.5.8/0.5.9/0.5.10 全 ICE signal 11（gcc/clang rc=0）；但 qualified `boost::parser::string("a")` 不崩、`using boost::parser::string;` 也不崩，只 using-directive 路径崩；godbolt https://godbolt.org/z/hn7MYrGq7 ；草稿 drafts/issue_parser_ice.md（已改正原稿「decltype 表达式」的错误表述）。
- Q11（不新开）：`using b::addressof;` 在全局后 unqualified `addressof(a)` ambiguous —— 是 #91（std 库在全局命名空间）同族，已在 comment_91.md 的 second witness；非新根因。
- 其它归类：windows.h 6 = #2184（__GLIBCXX__/_GLIBCXX_HAS_GTHREADS 未定义）；operator, 5 = #2142 族；describe mfn = #1992（static 重载被丢）。

## Boost 第五轮（6 库，-std=c++23 -O0 -DBOOST_NO_AUTO_PTR=1）
smart_ptr 288 / unordered 106 / range 191 / optional 75 / variant2 65 / describe 49 = **774 .cpp**
- ftlc 过 618（79.8%）；ftlc 败 gcc 过 33；双方败 123
- 33 归类：windows.h 6 (#2184) · addressof 6 (#91) · operator, 5 (#2142) · Q10 friend 顺序 5 · iterator_traits 2 · invoke_swap 2 · describe mfn 1 (#1992) · make_optional 1 · noexcept_move 1 · basic_xml_iarchive 1 · variant_alternative 1 · is_nothrow_move_assignable 1 · deduction_tests 1
- 累计五轮 40 库 4451 .cpp
