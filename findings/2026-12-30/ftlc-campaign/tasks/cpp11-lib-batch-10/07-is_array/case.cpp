// is_array (C++11, <type_traits>) — cppreference: cpp/types/is_array
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S {};
static_assert( std::is_array<int[]>::value, "");
static_assert( std::is_array<int[5]>::value, "");
static_assert( std::is_array<int[3][4]>::value, "");
static_assert( std::is_array<const int[2]>::value, "");
static_assert( std::is_array<int[][3]>::value, "");
static_assert( std::is_array<S[1]>::value, "");
static_assert(!std::is_array<int *>::value, "");
static_assert(!std::is_array<int &>::value, "");
static_assert(!std::is_array<int (&)[3]>::value, "");
static_assert(!std::is_array<int>::value, "");
static_assert(!std::is_array<void>::value, "");
static_assert(!std::is_array<int (*)[3]>::value, "");
int main() {
    int a[4]; (void)a;
    std::printf("unb=%d b5=%d b2d=%d ptr=%d ref=%d int=%d\n",
        (int)std::is_array<int[]>::value, (int)std::is_array<int[5]>::value,
        (int)std::is_array<int[3][4]>::value, (int)std::is_array<int *>::value,
        (int)std::is_array<int &>::value, (int)std::is_array<int>::value);
    return 0;
}
