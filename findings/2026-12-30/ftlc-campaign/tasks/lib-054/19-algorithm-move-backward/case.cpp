#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{-1, 1, 2, 3};
  std::move_backward(v.begin(), v.begin() + 3, v.end());
  std::cout << v[0] << v[1] << v[2] << v[3] << "\n";
  return (v[0] == -1 && v[1] == 1 && v[2] == 2 && v[3] == 3) ? 0 : 1;
}
