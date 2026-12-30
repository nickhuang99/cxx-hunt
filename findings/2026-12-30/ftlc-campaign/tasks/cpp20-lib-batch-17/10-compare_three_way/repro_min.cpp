// repro_min: std::compare_three_way returns an ordering, which must NOT convert to bool -> std::sort must reject it
#include <compare>
#include <algorithm>
#include <vector>
int main() {
  std::vector<int> v{3, 1, 2};
  std::sort(v.begin(), v.end(), std::compare_three_way{});
  return 0;
}
