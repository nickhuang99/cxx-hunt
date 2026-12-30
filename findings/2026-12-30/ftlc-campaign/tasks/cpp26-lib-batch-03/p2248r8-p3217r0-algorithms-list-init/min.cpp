#include <algorithm>
#include <vector>
#include <utility>
int main() {
  std::vector<std::pair<int,int>> v(2);
  std::ranges::fill(v, {1, 2});   // P2248R8: T deduces as pair<int,int> via default template arg
  return v[0].first + v[1].second;
}
