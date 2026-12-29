#include <cstdio>
#include <type_traits>
struct C { void f() noexcept; void g(); void h() const noexcept; };
struct D : C {};
static_assert(std::is_same<decltype(&C::f), void (C::*)() noexcept>::value,"m-ptr noexcept type");
static_assert(!std::is_same<decltype(&C::f), decltype(&C::g)>::value,"f!=g type");
static_assert(std::is_same<decltype(&C::h), void (C::*)() const noexcept>::value,"cv+noexcept");
static_assert(std::is_convertible<decltype(&C::f), void (C::*)()>::value,"conv to throwing ptr");
static_assert(!std::is_convertible<decltype(&C::g), void (C::*)() noexcept>::value,"no reverse conv");
static_assert(std::is_same<decltype(&D::f), void (C::*)() noexcept>::value,"inherited type");
int main(){ std::printf("ok\n"); return 0; }
