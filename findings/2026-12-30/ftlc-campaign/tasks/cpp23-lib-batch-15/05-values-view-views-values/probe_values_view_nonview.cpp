#include <ranges>
#include <map>
int main() {
  using VV = std::ranges::values_view<std::map<int, int>>;
  return sizeof(VV) > 0 ? 0 : 0;
}
