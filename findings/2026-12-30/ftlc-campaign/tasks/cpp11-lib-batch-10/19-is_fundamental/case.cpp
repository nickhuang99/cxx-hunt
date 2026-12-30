// is_fundamental (C++11, <type_traits>) — cppreference: cpp/types/is_fundamental
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

#include <cstddef>
struct S {};
enum E { e };
union U { int i; };
void fn() {}
static_assert( std::is_fundamental<int>::value, "");
static_assert( std::is_fundamental<const int>::value, "");
static_assert( std::is_fundamental<double>::value, "");
static_assert( std::is_fundamental<void>::value, "");
static_assert( std::is_fundamental<const void>::value, "");
static_assert( std::is_fundamental<const volatile void>::value, "");
static_assert( std::is_fundamental<std::nullptr_t>::value, "");
static_assert( std::is_fundamental<const std::nullptr_t>::value, "");
static_assert(!std::is_fundamental<int *>::value, "");
static_assert(!std::is_fundamental<int &>::value, "");
static_assert(!std::is_fundamental<int [3]>::value, "");
static_assert(!std::is_fundamental<S>::value, "");
static_assert(!std::is_fundamental<U>::value, "");
static_assert(!std::is_fundamental<E>::value, "");
static_assert(!std::is_fundamental<decltype(fn)>::value, "");
static_assert(!std::is_fundamental<decltype(&fn)>::value, "");
static_assert(std::is_fundamental<int>::value == std::is_fundamental<const int>::value, "cv");
int main() {
    std::printf("int=%d cint=%d double=%d void=%d cvoid=%d np=%d ptr=%d ref=%d arr=%d cls=%d union=%d enum=%d fn=%d\n",
        (int)std::is_fundamental<int>::value, (int)std::is_fundamental<const int>::value,
        (int)std::is_fundamental<double>::value, (int)std::is_fundamental<void>::value,
        (int)std::is_fundamental<const void>::value, (int)std::is_fundamental<std::nullptr_t>::value,
        (int)std::is_fundamental<int *>::value, (int)std::is_fundamental<int &>::value,
        (int)std::is_fundamental<int [3]>::value, (int)std::is_fundamental<S>::value,
        (int)std::is_fundamental<U>::value, (int)std::is_fundamental<E>::value,
        (int)std::is_fundamental<decltype(fn)>::value);
    return 0;
}
