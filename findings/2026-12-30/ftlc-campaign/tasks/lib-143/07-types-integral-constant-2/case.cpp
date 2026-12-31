#include <type_traits>
#include <cstdio>
int main() {
    std::printf("t=%d f=%d same=%d\n",
        (int)std::true_type::value, (int)std::false_type::value,
        (int)std::is_same<std::true_type, std::integral_constant<bool, true>>::value);
    return 0;
}
