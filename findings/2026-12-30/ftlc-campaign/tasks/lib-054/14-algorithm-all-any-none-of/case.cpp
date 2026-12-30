#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{2, 4, 6};
  bool a = std::all_of(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
  bool n = std::none_of(v.begin(), v.end(), [](int x){ return x < 0; });
  bool y = std::any_of(v.begin(), v.end(), [](int x){ return x > 5; });
  std::cout << a << n << y << "\n";
  return (a && n && y) ? 0 : 1;
}
