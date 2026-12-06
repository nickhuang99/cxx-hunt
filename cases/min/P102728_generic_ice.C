// PR102728 触发轴 A（泛型 lambda）：[]<class U>(U){} 字面量出现在 return-type-requirement 里。
// 标准：泛型闭包只有 conversion FUNCTION TEMPLATE，对 void(*)() 推导不出 U ⇒ 要求为 FALSE，
//       故 !IsLambda<void(*)()> 为 TRUE。
// 期望退出码：gcc16.2.0(c++20) = 1，**且 stderr 含 "internal compiler error: Segmentation fault"**
//             gcc11.4.0            = 1，同样 ICE
//             clang13.0.1          = 1（它把要求判为 TRUE，与标准不符；clang 不是判据，只记录）
// 崩溃栈：template_parms_to_args(pt.cc:5045) ← tsubst_template_decl ← tsubst_lambda_expr(pt.cc:21209)
//         ← tsubst_expr ← tsubst_parameter_mapping(constraint.cc:1834) ← satisfy_atom
//         —— 即「约束满足求值」路径上替换 lambda 时崩溃。
// 见 P102728_generic_equivalent.C：同一约束的等价式在 GCC 上 rc=0，是同一编译器的自相矛盾。
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    { t } -> std::convertible_to<decltype([]<class U>(U){})>;
};
static_assert(!IsLambda<void (*)()>);
