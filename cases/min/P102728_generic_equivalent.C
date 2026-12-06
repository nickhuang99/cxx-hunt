// PR102728 对照丙（轴 A 的等价式）：与 P102728_generic_ice.C 的约束逐字等价。
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
// 对照价值：GCC 对等价式 rc=0、对复合需求形式 ICE —— 差异只来自「写法」，不来自语义。
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    t;
    requires std::convertible_to<decltype((t)), decltype([]<class U>(U){})>;
};
static_assert(!IsLambda<void (*)()>);
