// in_place_t / in_place_type_t / in_place_index_t tags (C++17, P0032R3)
#include <utility>
#include <optional>
#include <any>
#include <variant>
#include <cstdio>
#include <type_traits>
int main() {
    static_assert(std::is_empty_v<std::in_place_t>);
    static_assert(std::is_same_v<decltype(std::in_place), std::in_place_t const>);
    static_assert(std::is_same_v<decltype(std::in_place_type<int>), std::in_place_type_t<int> const>);
    static_assert(std::is_same_v<decltype(std::in_place_index<0>), std::in_place_index_t<0> const>);
    std::optional<int> o(std::in_place, 3);                        // in_place_t
    std::optional<int> o2(std::in_place);                           // in_place_t default
    std::any a(std::in_place_type<std::pair<int,int>>, 1, 2);      // in_place_type_t
    std::variant<int, double> v(std::in_place_index<1>, 2.5);      // in_place_index_t
    std::variant<int, double> v2(std::in_place_type<double>, 3.5);
    printf("%d %d %d %.1f %.1f %d\n", *o, (int)o2.has_value(), std::any_cast<std::pair<int,int>>(a).second,
           std::get<1>(v), std::get<1>(v2), (int)v.index());
    return 0;
}
