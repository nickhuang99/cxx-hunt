#include <tuple>
#include <utility>
#include <string>
#include <type_traits>
#include <array>
#include <typeinfo>
#include <cstdio>

template <class T> struct wrap { using type = T; };

int main() {
    using T = std::tuple<int, double, std::string>;
    static_assert(std::is_same<std::tuple_element_t<0, T>, int>::value, "te_t 0");
    static_assert(std::is_same<std::tuple_element_t<1, T>, double>::value, "te_t 1");
    static_assert(std::is_same<std::tuple_element_t<2, T>, std::string>::value, "te_t 2");
    static_assert(std::is_same<std::tuple_element_t<0, std::pair<char, long>>, char>::value, "pair te_t 0");
    static_assert(std::is_same<std::tuple_element_t<1, std::pair<char, long>>, long>::value, "pair te_t 1");
    // array support
    static_assert(std::is_same<std::tuple_element_t<0, std::array<int, 3>>, int>::value, "array te_t");

    // in alias / template parameter positions
    wrap<std::tuple_element_t<1, T>>::type d = 2.5;
    std::printf("te=%s d=%.1f\n", typeid(std::tuple_element_t<0, T>).name(), d);
#ifdef __cpp_lib_tuple_element_t
    std::printf("ftm=%ldL\n", (long)__cpp_lib_tuple_element_t);
#else
    std::printf("ftm=absent\n");
#endif
    return 0;
}
