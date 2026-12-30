#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.end();
  std::cout << (it == v.begin() + v.size()) << " " << *(it - 1) << "\n";
  return (it == v.begin() + v.size() && *(it - 1) == 3) ? 0 : 1;
}
