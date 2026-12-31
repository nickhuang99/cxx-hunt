#include <tuple>
#include <cstdio>
int main() {
    auto t = std::tuple_cat(std::make_tuple(1), std::make_tuple(2.5, 'c'), std::tuple<>());
    std::printf("size=%d a=%d b=%.1f c=%c\n", (int)std::tuple_size<decltype(t)>::value,
        std::get<0>(t), std::get<1>(t), std::get<2>(t));
    return 0;
}
