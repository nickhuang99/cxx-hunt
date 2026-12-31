#include <type_traits>
#include <cstdio>
int main() {
    using C = std::integral_constant<int, 5>;
    using T = std::bool_constant<true>;
    std::printf("v=%d t=%d conv=%d\n", C::value, (int)T::value, (int)C{});
    return 0;
}
