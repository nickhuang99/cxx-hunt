// PR102728 指纹用例：非捕获、非泛型 lambda 字面量出现在 compound-requirement 的
// return-type-requirement 里。
//
// 判据（不依赖 clang）：[expr.prim.req.compound]/1 [Example 1] 规定
//     { E1 } -> C<A...>;   等价于   E1; requires C<decltype((E1)), A...>;
// 注意 decltype((E1)) 是**隐式填入的第一个实参**——所以约束 C 总要多一个参数位。
// 本文件是「左式」；P102728_equivalent.C 是同一约束的「右式」。
//
// 期望退出码（本分支实测）：
//   gcc16.2.0 -std=c++20 : 1  ← 误拒：要求按标准为 TRUE，GCC 算成 FALSE
//   gcc16.2.0 -std=c++23 : 1
//   gcc11.4.0 -std=c++20 : 1  ← 同一缺陷更早即存在
//   clang13.0.1          : 0  ← 仅参考，不是判据
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    { t } -> std::convertible_to<decltype(+[]{})>;
};
static_assert(IsLambda<void (*)()>);   // 标准：TRUE（convertible_to<void(*)(), void(*)()>）
