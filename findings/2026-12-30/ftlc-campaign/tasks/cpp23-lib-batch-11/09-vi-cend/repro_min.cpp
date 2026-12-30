// std::ranges::view_interface<D>::cend() (C++23, [range.view.interface]) returns ranges::cend(derived)
#include <ranges>
#include <vector>
struct V : std::ranges::view_interface<V> {
  std::vector<int> d{1};
  auto begin() { return d.begin(); } auto end() { return d.end(); }
  auto begin() const { return d.cbegin(); } auto end() const { return d.cend(); }
};
int main() { V v; return (int)(v.cend() - v.cbegin()); }
