// PR102728 触发轴 C（noexcept 复合需求）：{ t } noexcept -> C<...> 里出现 lambda 字面量。
// 标准：noexcept 只追加「表达式不抛」这一条，不改变 return-type-requirement 的语义 ⇒ 要求为 TRUE。
// 期望退出码：gcc16.2.0(c++20) = 1 / gcc11.4.0 = 1 / clang13.0.1 = 0
// 另：gcc16 在 stderr 另给一条 "warning: no return statement in function returning non-void"，
//     正落在 decltype(+[]{}) 那个 lambda 上 —— 与不带 noexcept 的基线同一条伪诊断。
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    { t } noexcept -> std::convertible_to<decltype(+[]{})>;
};
static_assert(IsLambda<void (*)()>);
