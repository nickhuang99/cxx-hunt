// is_class (C++11, <type_traits>) — cppreference: cpp/types/is_class
// 引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），
// 用于编译期重载/分派。此处按 cppreference 的 Definition 与 Possible implementation 全覆盖。
#include <type_traits>
#include <cstddef>
#include <cstdio>

struct S { int x; };
class C { int y; public: C() : y(0) {} virtual ~C() {} };
class Abstract { public: virtual void f() = 0; };
struct Empty {};
union U { int i; };
enum E { e };
enum class EC { a };
static_assert( std::is_class<S>::value, "");
static_assert( std::is_class<C>::value, "");
static_assert( std::is_class<const S>::value, "");
static_assert( std::is_class<volatile S>::value, "");
static_assert( std::is_class<Empty>::value, "");
static_assert(std::is_class<Abstract>::value, "abstract class is a class type");
static_assert(!std::is_class<U>::value, "");
static_assert(!std::is_class<E>::value, "");
static_assert(!std::is_class<EC>::value, "");
static_assert(!std::is_class<int>::value, "");
static_assert(!std::is_class<S *>::value, "");
static_assert(!std::is_class<S &>::value, "");
static_assert(!std::is_class<void>::value, "");
int main() {
    std::printf("S=%d C=%d cS=%d Empty=%d U=%d E=%d int=%d\n",
        (int)std::is_class<S>::value, (int)std::is_class<C>::value,
        (int)std::is_class<const S>::value, (int)std::is_class<Empty>::value,
        (int)std::is_class<U>::value, (int)std::is_class<E>::value,
        (int)std::is_class<int>::value);
    return 0;
}
