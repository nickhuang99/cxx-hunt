#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.begin();
  *it = 10;
  std::cout << v[0] << " " << (v.begin() + 3 == v.end()) << "\n";
  return (v[0] == 10 && v.begin() + 3 == v.end()) ? 0 : 1;
}
