// PR102728 对照戊（轴 C 的对照）：noexcept 复合需求 + 显式指针型 → 不触发。
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    { t } noexcept -> std::convertible_to<void (*)()>;
};
static_assert(IsLambda<void (*)()>);
