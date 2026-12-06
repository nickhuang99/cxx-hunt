// PR102728 对照乙（去掉 lambda）：把 decltype(+[]{}) 写成等价的 void(*)()。
// 作用：排除「convertible_to 对函数指针为假」这一解释 —— 缺陷是 lambda 出现的位置。
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
#include <concepts>
template<class T>
concept IsLambda = requires(T t) {
    { t } -> std::convertible_to<void (*)()>;
};
static_assert(IsLambda<void (*)()>);
