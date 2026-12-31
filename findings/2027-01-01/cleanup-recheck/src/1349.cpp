#include <algorithm>
#include <vector>
#include <utility>
int main() {
  std::vector<std::pair<int,int>> v(2);
  std::ranges::fill(v, {1, 2});
  return v[0].first + v[1].second;
}
