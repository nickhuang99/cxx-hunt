#include <type_traits>
#include <cstdio>
int main() {
    typedef std::is_integral<int> T;
    typedef std::is_integral<double> F;
    std::printf("int=%d double=%d type_is_ic=%d\n", (int)T::value, (int)F::value,
                (int)std::is_same<F::type, std::integral_constant<bool, false> >::value);
    return 0;
}
