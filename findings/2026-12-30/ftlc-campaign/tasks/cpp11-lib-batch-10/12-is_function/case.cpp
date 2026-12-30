// is_function (C++11, <type_traits>) — cppreference: cpp/types/is_function
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

#include <functional>
void f() {}
int g(int, double) { return 0; }
typedef int F(double);
struct Functor { int operator()(int) const { return 0; } };
struct S {};
static_assert( std::is_function<F>::value, "");
static_assert( std::is_function<int(int)>::value, "");
static_assert( std::is_function<int(double, char)>::value, "");
static_assert( std::is_function<void()>::value, "");
static_assert( std::is_function<int(...)>::value, "");
static_assert( std::is_function<decltype(f)>::value, "");
static_assert( std::is_function<decltype(g)>::value, "");
static_assert(!std::is_function<F *>::value, "pointer to function is not a function type");
static_assert(!std::is_function<F &>::value, "");
static_assert(!std::is_function<std::function<int(int)> >::value, "std::function is a class");
static_assert(!std::is_function<Functor>::value, "functor is a class");
static_assert(!std::is_function<S>::value, "");
static_assert(!std::is_function<int>::value, "");
// C++11 lambda: 闭包类型是类类型，不是函数类型
int main() {
    auto lam = [](int x) { return x + 1; };
    std::printf("F=%d int_int=%d declf=%d Fp=%d Fref=%d stdfn=%d lam=%d fn=%d\n",
        (int)std::is_function<F>::value, (int)std::is_function<int(int)>::value,
        (int)std::is_function<decltype(f)>::value, (int)std::is_function<F *>::value,
        (int)std::is_function<F &>::value, (int)std::is_function<std::function<int(int)> >::value,
        (int)std::is_function<decltype(lam)>::value, lam(1));
    return 0;
}
