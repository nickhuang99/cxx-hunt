// is_union (C++11, <type_traits>) — cppreference: cpp/types/is_union
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

union U { int i; float f; };
union U2 { char c[8]; };
struct WithU { union { int a; double b; }; };
struct S { int x; };
class C { int x; };
enum E { e };
static_assert( std::is_union<U>::value, "");
static_assert( std::is_union<U2>::value, "");
static_assert( std::is_union<const U>::value, "");
static_assert( std::is_union<volatile U>::value, "");
static_assert(!std::is_union<WithU>::value, "struct containing anon union is a struct");
static_assert(!std::is_union<S>::value, "");
static_assert(!std::is_union<C>::value, "");
static_assert(!std::is_union<E>::value, "");
static_assert(!std::is_union<int>::value, "");
static_assert(!std::is_union<U &>::value, "");
static_assert(!std::is_union<U *>::value, "");
static_assert(!std::is_class<U>::value, "");
static_assert(std::is_class<S>::value && std::is_class<C>::value, "");
int main() {
    std::printf("U=%d cU=%d WithU=%d S=%d C=%d int=%d\n",
        (int)std::is_union<U>::value, (int)std::is_union<const U>::value,
        (int)std::is_union<WithU>::value, (int)std::is_union<S>::value,
        (int)std::is_union<C>::value, (int)std::is_union<int>::value);
    return 0;
}
