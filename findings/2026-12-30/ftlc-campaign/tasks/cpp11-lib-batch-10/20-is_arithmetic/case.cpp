// is_arithmetic (C++11, <type_traits>) — cppreference: cpp/types/is_arithmetic
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

#include <cstddef>
enum E { e };
struct S {};
static_assert( std::is_arithmetic<int>::value, "");
static_assert( std::is_arithmetic<const int>::value, "");
static_assert( std::is_arithmetic<volatile double>::value, "");
static_assert( std::is_arithmetic<bool>::value, "");
static_assert( std::is_arithmetic<char>::value, "");
static_assert( std::is_arithmetic<wchar_t>::value, "");
static_assert( std::is_arithmetic<long double>::value, "");
static_assert(std::is_arithmetic<int>::value == (std::is_integral<int>::value || std::is_floating_point<int>::value), "");
static_assert(!std::is_arithmetic<void>::value, "");
static_assert(!std::is_arithmetic<std::nullptr_t>::value, "");
static_assert(!std::is_arithmetic<E>::value, "");
static_assert(!std::is_arithmetic<int *>::value, "");
static_assert(!std::is_arithmetic<int &>::value, "");
static_assert(!std::is_arithmetic<int [3]>::value, "");
static_assert(!std::is_arithmetic<S>::value, "");
int main() {
    // 矩阵：arithmetic == integral || floating_point
    typedef int T1; typedef const double T2; typedef void T3;
    typedef std::nullptr_t T4; typedef E T5; typedef S T6; typedef int *T7;
    std::printf("int=%d cdouble=%d bool=%d void=%d np=%d enum=%d cls=%d ptr=%d\n",
        (int)std::is_arithmetic<T1>::value, (int)std::is_arithmetic<T2>::value,
        (int)std::is_arithmetic<bool>::value, (int)std::is_arithmetic<T3>::value,
        (int)std::is_arithmetic<T4>::value, (int)std::is_arithmetic<T5>::value,
        (int)std::is_arithmetic<T6>::value, (int)std::is_arithmetic<T7>::value);
    return 0;
}
