// Minimal repro: lexicographical_compare_three_way accepts a bool comparator (Mandates: comparison category type)
#include <algorithm>
#include <vector>
int main() {
  std::vector<int> a{1}, b{2};
  auto r = std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end(),
                                                  [](int x, int y) { return x < y; });
  return r < 0;
}
