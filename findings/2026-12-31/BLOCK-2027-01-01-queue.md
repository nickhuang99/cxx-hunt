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
