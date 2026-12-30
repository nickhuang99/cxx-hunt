// std::tuple_size (C++11, utility/tuple_size + container/array)
#include <tuple>
#include <array>
#include <utility>
#include <cstdio>
int main() {
    static_assert(std::tuple_size<std::tuple<int,double,char>>::value == 3, "tuple");
    static_assert(std::tuple_size<std::array<int,5>>::value == 5, "array");
    static_assert(std::tuple_size<std::pair<int,float>>::value == 2, "pair");
    static_assert(std::tuple_size<std::tuple<>>::value == 0, "empty tuple");
    static_assert(std::tuple_size<const std::tuple<int,char>>::value == 2, "const tuple");
    static_assert(std::tuple_size<std::array<double,0>>::value == 0, "empty array");
    std::tuple<int,int,int> t(1,2,3);
    auto n = std::tuple_size<decltype(t)>::value;
    printf("value=%zu n=%zu\n", std::tuple_size<std::tuple<int,double,char>>::value, n);
    return 0;
}
