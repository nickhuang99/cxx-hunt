#include <utility>
#include <iostream>
int main() {
  std::pair<int, int> p = std::make_pair(3, 4);
  std::cout << p.first + p.second << "\n";
  return p.first + p.second == 7 ? 0 : 1;
}
