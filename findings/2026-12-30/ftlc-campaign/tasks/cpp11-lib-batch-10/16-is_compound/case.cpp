// is_compound (C++11, <type_traits>) — cppreference: cpp/types/is_compound
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S {};
union U { int i; };
enum E { e };
void f() {}
static_assert( std::is_compound<int *>::value, "");
static_assert( std::is_compound<int &>::value, "");
static_assert( std::is_compound<int &&>::value, "");
static_assert( std::is_compound<int [3]>::value, "");
static_assert( std::is_compound<S>::value, "");
static_assert( std::is_compound<U>::value, "");
static_assert( std::is_compound<E>::value, "");
static_assert( std::is_compound<decltype(f)>::value, "");
static_assert( std::is_compound<decltype(&f)>::value, "");
static_assert( std::is_compound<int S::*>::value, "");
static_assert( std::is_compound<const int *>::value, "");
static_assert(!std::is_compound<int>::value, "");
static_assert(!std::is_compound<double>::value, "");
static_assert(!std::is_compound<void>::value, "");
static_assert(!std::is_compound<const void>::value, "");
static_assert(!std::is_compound<std::nullptr_t>::value, "");
// cppreference: any C++ type is either fundamental or compound
template <typename T> struct check { static_assert(std::is_compound<T>::value != std::is_fundamental<T>::value, "partition"); };
check<int> c1; check<int*> c2; check<void> c3; check<std::nullptr_t> c4; check<S> c5;
int main() {
    std::printf("intp=%d ref=%d arr=%d cls=%d union=%d enum=%d fn=%d fp=%d int=%d void=%d np=%d\n",
        (int)std::is_compound<int *>::value, (int)std::is_compound<int &>::value,
        (int)std::is_compound<int [3]>::value, (int)std::is_compound<S>::value,
        (int)std::is_compound<U>::value, (int)std::is_compound<E>::value,
        (int)std::is_compound<decltype(f)>::value, (int)std::is_compound<decltype(&f)>::value,
        (int)std::is_compound<int>::value, (int)std::is_compound<void>::value,
        (int)std::is_compound<std::nullptr_t>::value);
    return 0;
}
