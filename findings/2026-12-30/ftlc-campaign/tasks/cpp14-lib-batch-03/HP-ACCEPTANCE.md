# HP 验收 · cpp14-lib-batch-03（task 01a2c644-6623-7e26-8340-2b5b3f0ecd6e（task id 全量），C++14 utility 20 成员）

- 20 成员：2 支持（exchange、integer_sequence）+ 18 DIFF（同一根因）→ **1 条新 issue #1569**
- HP 亲测（-std=c++14 -O0，0.5.5 / 0.5.6 / gcc 16.2）：
  - `std::plus<int>::first_argument_type` 与 `std::negate<int>::argument_type`：ftlc 0.5.5=1、0.5.6=1、gcc=0（`no type named 'first_argument_type' in 'std::plus<int>'`）
  - probe_member_typedefs 0.5.5/0.5.6 均 `first_argument_type=0 second_argument_type=0 result_type=0`
  - 18 个 typed 函数对象（plus/minus/multiplies/divides/modulus/bit_and/or/xor/not/equal_to/not_equal_to/greater/less/greater_equal/less_equal/logical_and + unary negate/bit_not）缺 member typedefs → 合并 **#1569**（godbolt sxazYfPGb；prelude pointer utility.hpp:187-263）
  - 派生 DIFF：bit_and/or/not/xor 族 `bit_and<int>(1.5,2.5)` 归 **known #1555**；logical_and<int>(0.5,0.5) 归 **known #1554**；`std::less l;` CTAD 归 **known #1330**（均 open）
  - case.cpp 三方 md5 一致（typed 与透明 X<void> 调用本身都正常），DIFF 只在 typedefs/负例
- 查重：first_argument_type→0、result_type plus→0、binary_function typedefs→0、std::plus member types→0、C++14 function objects typedefs→0
- 结论：worker 交付真实；1 条新 issue #1569（正文含 godbolt 短链 + Dedup 段）。
