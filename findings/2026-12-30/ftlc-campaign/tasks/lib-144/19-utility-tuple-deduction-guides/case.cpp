#include <tuple>
#include <type_traits>
#include <cstdio>
int main() {
    std::tuple t{1, 2.0, 'c'};
    std::printf("size=%d is=%d\n", (int)std::tuple_size<decltype(t)>::value,
        (int)std::is_same<decltype(t), std::tuple<int, double, char>>::value);
    return 0;
}
