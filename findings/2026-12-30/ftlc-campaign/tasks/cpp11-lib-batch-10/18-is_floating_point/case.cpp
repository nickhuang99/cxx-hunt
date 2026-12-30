// is_floating_point (C++11, <type_traits>) — cppreference: cpp/types/is_floating_point
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S {};
static_assert( std::is_floating_point<float>::value, "");
static_assert( std::is_floating_point<double>::value, "");
static_assert( std::is_floating_point<long double>::value, "");
static_assert( std::is_floating_point<const double>::value, "");
static_assert( std::is_floating_point<volatile float>::value, "");
static_assert(!std::is_floating_point<int>::value, "");
static_assert(!std::is_floating_point<bool>::value, "");
static_assert(!std::is_floating_point<char>::value, "");
static_assert(!std::is_floating_point<double *>::value, "");
static_assert(!std::is_floating_point<double &>::value, "");
static_assert(!std::is_floating_point<S>::value, "");
static_assert(!std::is_floating_point<void>::value, "");
static_assert(!std::is_floating_point<std::nullptr_t>::value, "");
int main() {
    std::printf("float=%d double=%d ld=%d cdouble=%d int=%d bool=%d ptr=%d void=%d\n",
        (int)std::is_floating_point<float>::value, (int)std::is_floating_point<double>::value,
        (int)std::is_floating_point<long double>::value,
        (int)std::is_floating_point<const double>::value,
        (int)std::is_floating_point<int>::value, (int)std::is_floating_point<bool>::value,
        (int)std::is_floating_point<double *>::value, (int)std::is_floating_point<void>::value);
    return 0;
}
