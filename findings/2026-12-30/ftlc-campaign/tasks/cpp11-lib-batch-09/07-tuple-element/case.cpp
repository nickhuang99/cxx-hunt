// std::tuple_element (C++11, utility/tuple_element + container/array)
#include <tuple>
#include <array>
#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    static_assert(std::is_same<std::tuple_element<0, std::tuple<int,double,char>>::type, int>::value, "t0");
    static_assert(std::is_same<std::tuple_element<1, std::tuple<int,double,char>>::type, double>::value, "t1");
    static_assert(std::is_same<std::tuple_element<2, std::tuple<int,double,char>>::type, char>::value, "t2");
    static_assert(std::is_same<std::tuple_element<1, std::array<long,3>>::type, long>::value, "arr");
    static_assert(std::is_same<std::tuple_element<0, std::pair<int,float>>::type, int>::value, "pair0");
    static_assert(std::is_same<std::tuple_element<1, std::pair<int,float>>::type, float>::value, "pair1");
    static_assert(std::is_same<std::tuple_element<0, const std::tuple<int,double>>::type, const int>::value, "const");
    typedef std::tuple_element<0, std::tuple<int,double>>::type T0;
    T0 v = 42;
    printf("T0=%d sizeof=%zu\n", v, sizeof(std::tuple_element<1, std::tuple<int,double>>::type));
    return 0;
}
