// neg: common_comparison_category_t with a non-category type is void, and void has no ::type
#include <compare>
#include <type_traits>
int main() {
  using T = std::common_comparison_category_t<int>;
  static_assert(std::is_same_v<T, void>);
  return 0;
}
