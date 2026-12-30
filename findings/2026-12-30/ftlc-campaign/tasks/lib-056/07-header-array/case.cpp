#include <array>
#include <algorithm>
#include <iostream>
int main() {
  std::array<int, 4> a{{3, 1, 4, 1}};
  std::sort(a.begin(), a.end());
  std::cout << a.size() << a.front() << a.back() << "\n";
  return (a.size() == 4 && a.front() == 1 && a.back() == 4) ? 0 : 1;
}
