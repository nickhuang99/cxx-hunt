#include <type_traits>
#include <cstdio>
struct B {}; struct D : B {};
int main() {
    typedef std::is_base_of<B, D> T;
    std::printf("value=%d type_is_ic=%d neg=%d\n", (int)T::value,
                (int)std::is_same<T::type, std::integral_constant<bool, true> >::value,
                (int)std::is_base_of<D, B>::value);
    return 0;
}
