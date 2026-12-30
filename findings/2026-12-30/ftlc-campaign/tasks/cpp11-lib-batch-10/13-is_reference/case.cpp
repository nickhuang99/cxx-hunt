// is_reference (C++11, <type_traits>) — cppreference: cpp/types/is_reference
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S {};
static_assert( std::is_reference<int &>::value, "");
static_assert( std::is_reference<int &&>::value, "");
static_assert( std::is_reference<const int &>::value, "");
static_assert( std::is_reference<volatile int &>::value, "");
static_assert( std::is_reference<S &>::value, "");
static_assert( std::is_reference<int *&>::value, "");
static_assert( std::is_reference<int (&)[3]>::value, "");
static_assert( std::is_reference<int (&)(int)>::value, "");
static_assert(!std::is_reference<int>::value, "");
static_assert(!std::is_reference<int *>::value, "");
static_assert(!std::is_reference<std::nullptr_t>::value, "");
static_assert(!std::is_reference<void>::value, "");
template <typename T> struct strip { typedef T type; };
template <typename T> struct strip<T &> { typedef T type; };
template <typename T> struct strip<T &&> { typedef T type; };
static_assert(std::is_same<strip<int &>::type, int>::value, "");
static_assert(std::is_same<strip<const int &&>::type, const int>::value, "");
int main() {
    int x = 5; int &r = x; int &&rr = 7;
    std::printf("lr=%d rr=%d cint=%d int=%d ptr=%d strip=%d %d\n",
        (int)std::is_reference<decltype(r)>::value,
        (int)std::is_reference<decltype(rr)>::value,
        (int)std::is_reference<const int &>::value,
        (int)std::is_reference<int>::value,
        (int)std::is_reference<int *>::value,
        (int)std::is_same<strip<int &>::type, int>::value,
        (int)std::is_same<strip<const int &&>::type, const int>::value);
    return 0;
}
