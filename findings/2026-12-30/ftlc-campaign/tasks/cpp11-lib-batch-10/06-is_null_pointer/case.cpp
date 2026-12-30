// is_null_pointer (C++11, <type_traits>) — cppreference: cpp/types/is_null_pointer
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

static_assert( std::is_null_pointer<std::nullptr_t>::value, "");
static_assert( std::is_null_pointer<const std::nullptr_t>::value, "");
static_assert( std::is_null_pointer<volatile std::nullptr_t>::value, "");
static_assert( std::is_null_pointer<const volatile std::nullptr_t>::value, "");
static_assert( std::is_null_pointer<decltype(nullptr)>::value, "");
static_assert(!std::is_null_pointer<decltype(NULL)>::value, "");  // NULL is 0L/0 -> integer
static_assert(!std::is_null_pointer<void *>::value, "");
static_assert(!std::is_null_pointer<int>::value, "");
static_assert(!std::is_pointer<std::nullptr_t>::value, "");
static_assert( std::is_void<std::nullptr_t *>::value == false, "");
int main() {
    std::printf("np=%d cnp=%d vnp=%d nullp=%d int=%d\n",
        (int)std::is_null_pointer<std::nullptr_t>::value,
        (int)std::is_null_pointer<const std::nullptr_t>::value,
        (int)std::is_null_pointer<volatile std::nullptr_t>::value,
        (int)std::is_null_pointer<void *>::value,
        (int)std::is_null_pointer<int>::value);
    return 0;
}
