#include <type_traits>

class A;
struct B {
    B() {}
    B(const A &) {}
};
class A : B {};

static_assert(std::is_convertible_v<A, B>);

int main() {
    void( true ? B{} : A{} );
}
