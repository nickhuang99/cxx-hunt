// is_pointer (C++11, <type_traits>) — cppreference: cpp/types/is_pointer
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S { int m; void f(); };
static_assert( std::is_pointer<int *>::value, "");
static_assert( std::is_pointer<const int *>::value, "");
static_assert( std::is_pointer<int *const>::value, "");
static_assert( std::is_pointer<int **>::value, "");
static_assert( std::is_pointer<void *>::value, "");
static_assert( std::is_pointer<int (*)(double)>::value, "");
static_assert( std::is_pointer<int (*)[3]>::value, "");
static_assert(!std::is_pointer<int>::value, "");
static_assert(!std::is_pointer<int &>::value, "");
static_assert(!std::is_pointer<int[]>::value, "");
static_assert(!std::is_pointer<int S::*>::value, "");
static_assert(!std::is_pointer<void (S::*)(void)>::value, "");
static_assert(!std::is_pointer<std::nullptr_t>::value, "");
int main() {
    std::printf("intp=%d constp=%d fnp=%d arrp=%d memp=%d int=%d ref=%d\n",
        (int)std::is_pointer<int *>::value, (int)std::is_pointer<const int *>::value,
        (int)std::is_pointer<int (*)(double)>::value, (int)std::is_pointer<int (*)[3]>::value,
        (int)std::is_pointer<int S::*>::value, (int)std::is_pointer<int>::value,
        (int)std::is_pointer<int &>::value);
    return 0;
}
