// is_enum (C++11, <type_traits>) — cppreference: cpp/types/is_enum
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

enum E { e0, e1 };
enum E2 : unsigned char { f0 };
enum class EC { a, b };
enum class EC2 : short { c };
struct Host { enum Inner { i0 }; };
static_assert( std::is_enum<E>::value, "");
static_assert( std::is_enum<E2>::value, "");
static_assert( std::is_enum<EC>::value, "");
static_assert( std::is_enum<EC2>::value, "");
static_assert( std::is_enum<const E>::value, "");
static_assert( std::is_enum<Host::Inner>::value, "");
static_assert(!std::is_enum<int>::value, "");
static_assert(!std::is_enum<Host>::value, "");
static_assert(!std::is_enum<EC &>::value, "");
static_assert(!std::is_enum<EC *>::value, "");
static_assert(!std::is_enum<bool>::value, "");
int main() {
    std::printf("E=%d E2=%d EC=%d EC2=%d cE=%d int=%d Host=%d\n",
        (int)std::is_enum<E>::value, (int)std::is_enum<E2>::value,
        (int)std::is_enum<EC>::value, (int)std::is_enum<EC2>::value,
        (int)std::is_enum<const E>::value, (int)std::is_enum<int>::value,
        (int)std::is_enum<Host>::value);
    return 0;
}
