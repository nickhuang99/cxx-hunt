#include <compare>
#include <iostream>
#include <type_traits>

template<class... Ts>
using cat = std::common_comparison_category_t<Ts...>;

int main()
{
    std::cout << std::boolalpha
              << "cat<strong,strong> == strong        : " << std::is_same_v<cat<std::strong_ordering, std::strong_ordering>, std::strong_ordering> << '\n'
              << "cat<strong,weak> == weak            : " << std::is_same_v<cat<std::strong_ordering, std::weak_ordering>, std::weak_ordering> << '\n'
              << "cat<weak,partial> == partial        : " << std::is_same_v<cat<std::weak_ordering, std::partial_ordering>, std::partial_ordering> << '\n'
              << "cat<strong,void> == void            : " << std::is_same_v<cat<std::strong_ordering, void>, void> << '\n';
}
