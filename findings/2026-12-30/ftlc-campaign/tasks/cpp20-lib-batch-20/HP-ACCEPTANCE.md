# HP 验收 · cpp20-lib-batch-20（task 01a2c644-66ae-7548-a9d1-8f244f084cd1，C++20 memory+iterator 20 成员）

- 20 成员：19 支持 + 1 DIFF（15-iterator_traits）→ **2 条新 issue #1575 / #1576**
- HP 亲测（-std=c++20 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - **#1575**（godbolt erro7j5oE）：非依赖 requires 表达式含非法类型 `constexpr bool b = requires { typename X::nope; };` ftlc=0（b==false）gcc/clang=1 → 违反 [expr.prim.req]/4；变体 min_requires_nondep_sizeof.cpp、probe_requires_nondep.cpp 均同
  - **#1576**（5naoWbE4K）：`std::common_iterator<int*,int*>` ftlc=0 gcc/clang=1（缺 !same_as 类模板约束检查；prelude type_traits.hpp:1392-1393 约束文本在）
  - case.cpp 三方 md5 一致 4a0d482b（功能本身正常），DIFF 只在负例探针
- 查重：requires-expression non-dependent→0、common_iterator same_as/constraint→0、requires ill-formed non-template→3（#1280 不同构造）；最近 #1280/#421 不重复
- 结论：worker 交付真实；2 条新 issue 正文含 godbolt 短链 + Dedup 段。
