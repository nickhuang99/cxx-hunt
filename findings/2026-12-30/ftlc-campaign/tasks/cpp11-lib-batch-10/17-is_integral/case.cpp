// is_integral (C++11, <type_traits>) — cppreference: cpp/types/is_integral
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdint>
#include <cstdio>

#include <cstddef>
#include <cstdint>
enum E { e };
struct S {};
static_assert( std::is_integral<bool>::value, "");
static_assert( std::is_integral<char>::value, "");
static_assert( std::is_integral<signed char>::value, "");
static_assert( std::is_integral<unsigned char>::value, "");
static_assert( std::is_integral<wchar_t>::value, "");
static_assert( std::is_integral<char16_t>::value, "");
static_assert( std::is_integral<char32_t>::value, "");
static_assert( std::is_integral<short>::value, "");
static_assert( std::is_integral<unsigned short>::value, "");
static_assert( std::is_integral<int>::value, "");
static_assert( std::is_integral<const unsigned int>::value, "");
static_assert( std::is_integral<volatile long>::value, "");
static_assert( std::is_integral<long long>::value, "");
static_assert( std::is_integral<unsigned long long>::value, "");
static_assert( std::is_integral<std::size_t>::value, "");
static_assert( std::is_integral<std::intptr_t>::value, "");
static_assert( std::is_integral<std::uintptr_t>::value, "");
static_assert( std::is_integral<std::intmax_t>::value, "");
static_assert(!std::is_integral<float>::value, "");
static_assert(!std::is_integral<double>::value, "");
static_assert(!std::is_integral<long double>::value, "");
static_assert(!std::is_integral<E>::value, "enum is not integral");
static_assert(!std::is_integral<int *>::value, "");
static_assert(!std::is_integral<int &>::value, "");
static_assert(!std::is_integral<S>::value, "");
static_assert(!std::is_integral<void>::value, "");
static_assert(!std::is_integral<std::nullptr_t>::value, "");
int main() {
    std::printf("bool=%d char=%d wchar=%d char16=%d char32=%d int=%d constuint=%d ll=%d usize=%d\n",
        (int)std::is_integral<bool>::value, (int)std::is_integral<char>::value,
        (int)std::is_integral<wchar_t>::value, (int)std::is_integral<char16_t>::value,
        (int)std::is_integral<char32_t>::value, (int)std::is_integral<int>::value,
        (int)std::is_integral<const unsigned int>::value,
        (int)std::is_integral<long long>::value, (int)std::is_integral<std::size_t>::value);
    std::printf("float=%d double=%d enum=%d ptr=%d cls=%d void=%d np=%d\n",
        (int)std::is_integral<float>::value, (int)std::is_integral<double>::value,
        (int)std::is_integral<E>::value, (int)std::is_integral<int *>::value,
        (int)std::is_integral<S>::value, (int)std::is_integral<void>::value,
        (int)std::is_integral<std::nullptr_t>::value);
    return 0;
}
