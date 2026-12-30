// is_scalar (C++11, <type_traits>) — cppreference: cpp/types/is_scalar
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

#include <cstddef>
struct S { int x; };
enum E { e };
static_assert( std::is_scalar<int>::value, "");
static_assert( std::is_scalar<const double>::value, "");
static_assert( std::is_scalar<bool>::value, "");
static_assert( std::is_scalar<char>::value, "");
static_assert( std::is_scalar<unsigned long long>::value, "");
static_assert( std::is_scalar<int *>::value, "");
static_assert( std::is_scalar<void *>::value, "");
static_assert( std::is_scalar<int (*)(int)>::value, "");
static_assert( std::is_scalar<int S::*>::value, "pointer to data member is scalar");
static_assert( std::is_scalar<void (S::*)()>::value, "pointer to member function is scalar");
static_assert( std::is_scalar<E>::value, "enum is scalar");
static_assert( std::is_scalar<std::nullptr_t>::value, "nullptr_t is scalar");
static_assert(!std::is_scalar<S>::value, "");
static_assert(!std::is_scalar<int [3]>::value, "");
static_assert(!std::is_scalar<int &>::value, "");
static_assert(!std::is_scalar<int (int)>::value, "");
static_assert(!std::is_scalar<void>::value, "");
int main() {
    // cppreference is_scalar example: is_scalar == (arithmetic||enum||pointer||member_pointer||null_pointer)
    std::printf("int=%d ptr=%d memp=%d memfp=%d enum=%d np=%d arr=%d ref=%d fn=%d void=%d cls=%d\n",
        (int)std::is_scalar<int>::value, (int)std::is_scalar<int *>::value,
        (int)std::is_scalar<int S::*>::value, (int)std::is_scalar<void (S::*)()>::value,
        (int)std::is_scalar<E>::value, (int)std::is_scalar<std::nullptr_t>::value,
        (int)std::is_scalar<int [3]>::value, (int)std::is_scalar<int &>::value,
        (int)std::is_scalar<int (int)>::value, (int)std::is_scalar<void>::value,
        (int)std::is_scalar<S>::value);
    return 0;
}
