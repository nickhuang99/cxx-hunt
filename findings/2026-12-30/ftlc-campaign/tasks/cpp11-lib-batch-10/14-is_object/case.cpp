// is_object (C++11, <type_traits>) — cppreference: cpp/types/is_object
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct cls {};
int fn(int) { return 0; }
static_assert( std::is_object<int>::value, "");
static_assert( std::is_object<const int>::value, "");
static_assert( std::is_object<int *>::value, "");
static_assert( std::is_object<int [3]>::value, "");
static_assert( std::is_object<cls>::value, "");
static_assert( std::is_object<std::nullptr_t>::value, "");
static_assert(!std::is_object<void>::value, "");
static_assert(!std::is_object<int &>::value, "");
static_assert(!std::is_object<cls &>::value, "");
static_assert(!std::is_object<int (int)>::value, "function type is not an object type");
static_assert(!std::is_object<decltype(fn)>::value, "");
static_assert(!std::is_object<int (&)(int)>::value, "");
static_assert(std::is_object<int (*)(int)>::value, "pointer to function IS an object");
static_assert(std::is_object<int cls::*>::value, "");
static_assert(std::is_object<void (cls::*)(int)>::value, "member function pointer IS an object");
int main() {
    // cppreference example: IS_OBJECT over the full matrix
    std::printf("void=%d int=%d intref=%d intp=%d intpref=%d cls=%d clsref=%d clsp=%d fn=%d fnpref=%d\n",
        (int)std::is_object<void>::value, (int)std::is_object<int>::value,
        (int)std::is_object<int &>::value, (int)std::is_object<int *>::value,
        (int)std::is_object<int *&>::value, (int)std::is_object<cls>::value,
        (int)std::is_object<cls &>::value, (int)std::is_object<cls *>::value,
        (int)std::is_object<int (int)>::value, (int)std::is_object<int (&)(int)>::value);
    return 0;
}
