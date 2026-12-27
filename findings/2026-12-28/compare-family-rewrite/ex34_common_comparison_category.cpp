#include <compare>
#include <iostream>
#include <type_traits>

// common_comparison_category picks the weakest of the given categories --
// and that is a compile-time check, not a runtime fallback.
// weak_ordering + partial_ordering -> partial_ordering
// strong_ordering + weak_ordering  -> weak_ordering
// and anything that is not a comparison category type -> void
template<class... Ts>
using cat = std::common_comparison_category_t<Ts...>;

int main()
{
    std::cout << std::boolalpha
              << "cat<strong,strong> == strong  : " << std::is_same_v<cat<std::strong_ordering, std::strong_ordering>, std::strong_ordering> << '\n'
              << "cat<strong,weak> == weak      : " << std::is_same_v<cat<std::strong_ordering, std::weak_ordering>, std::weak_ordering> << '\n'
              << "cat<weak,partial> == partial  : " << std::is_same_v<cat<std::weak_ordering, std::partial_ordering>, std::partial_ordering> << '\n'
              // counter-example: a non-category type collapses the result to void
              << "cat<strong,int> == void       : " << std::is_same_v<cat<std::strong_ordering, int>, void> << '\n'
              << "cat<weak,partial_ordering>    : " << std::is_same_v<cat<std::weak_ordering, std::partial_ordering>, std::partial_ordering> << '\n';
}
