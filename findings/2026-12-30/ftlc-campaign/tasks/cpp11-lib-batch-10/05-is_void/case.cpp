// is_void (C++11, <type_traits>) — cppreference: cpp/types/is_void
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

static_assert( std::is_void<void>::value, "");
static_assert( std::is_void<const void>::value, "");
static_assert( std::is_void<volatile void>::value, "");
static_assert( std::is_void<const volatile void>::value, "");
static_assert(!std::is_void<int>::value, "");
static_assert(!std::is_void<void *>::value, "");
static_assert(!std::is_void<std::nullptr_t>::value, "");
static_assert(!std::is_void<const int>::value, "");
static_assert(std::is_same<std::is_void<void>::value_type, bool>::value, "");
static_assert(std::is_same<std::is_void<void>::type, std::integral_constant<bool, true> >::value, "");
// cppreference example 的核心断言
int main() {
    std::printf("void=%d constvoid=%d voidp=%d int=%d nullptr=%d\n",
        (int)std::is_void<void>::value, (int)std::is_void<const void>::value,
        (int)std::is_void<void *>::value, (int)std::is_void<int>::value,
        (int)std::is_void<std::nullptr_t>::value);
    return 0;
}
