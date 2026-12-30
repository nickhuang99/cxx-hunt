#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2};
  auto it = v.emplace(v.begin() + 1, 5);
  std::cout << *it << " " << v.size() << " " << v[1] << "\n";
  return (*it == 5 && v.size() == 3 && v[1] == 5) ? 0 : 1;
}
