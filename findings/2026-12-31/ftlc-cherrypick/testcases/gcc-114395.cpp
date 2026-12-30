#include <type_traits>

struct A {
    int a;
};
struct B : public A {};

static_assert(!std::is_constructible_v<const B &, const A &>);
static_assert(!std::is_constructible_v<const B *, const A *>);

