// P102728 指纹用例（static_assert 版，3 行最小复现，来自报告 §7）：
// 约束里 lambda 字面量必须视为 void(*)()，std::convertible_to 恒真 ⇒ 断言应通过。
// 实测：gcc16.2.0(c++20) rc=1（误拒，并附 -Wreturn-type 伪诊断）、gcc11.4.0 rc=1、
//       clang13.0.1 rc=0；与 cases/orig/p102728.C 同一缺陷，但不依赖函数模板/显式特化。
// 标准判据：[expr.prim.req.compound]/1 Example 1 把该写法等价于
// requires { t; requires std::convertible_to<decltype((t)), decltype(+[]{})>; }，
// 后一写法在 GCC 上实测 rc=0（cases/min/P102728_equivalent.C）。
#include <concepts>
template<class T>
concept IsLambda = requires(T t) { { t } -> std::convertible_to<decltype(+[]{})>; };
static_assert(IsLambda<void (*)()>);
