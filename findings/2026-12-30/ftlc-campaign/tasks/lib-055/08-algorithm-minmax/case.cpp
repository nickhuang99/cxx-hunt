#include <algorithm>
#include <utility>
#include <iostream>
int main() {
  auto p = std::minmax(3, 1);
  auto q = std::minmax({4, 2, 8, 1});
  std::cout << p.first << p.second << " " << q.first << q.second << "\n";
  return (p.first == 1 && p.second == 3 && q.first == 1 && q.second == 8) ? 0 : 1;
}
