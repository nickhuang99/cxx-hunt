#include <tuple>
#include <type_traits>
#include <cstdio>
int main() {
    using T = std::tuple<int, double, char>;
    std::printf("0=%d 1=%d 2=%d\n",
        (int)std::is_same<std::tuple_element<0, T>::type, int>::value,
        (int)std::is_same<std::tuple_element<1, T>::type, double>::value,
        (int)std::is_same<std::tuple_element<2, T>::type, char>::value);
    return 0;
}
