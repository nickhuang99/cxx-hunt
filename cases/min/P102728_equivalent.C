// PR102728 对照甲（标准等价式的右式）：与 P102728_compound_lambda.C 的约束逐字等价。
// [expr.prim.req.compound]/1 [Example 1]： { E1 } -> C;  ≡  E1; requires C<decltype((E1))>;
//
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
// 与 P102728_compound_lambda.C 的 rc=1 直接冲突 = GCC 自相矛盾 = 误拒。
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    t;
    requires std::convertible_to<decltype((t)), decltype(+[]{})>;
};
static_assert(IsLambda<void (*)()>);
