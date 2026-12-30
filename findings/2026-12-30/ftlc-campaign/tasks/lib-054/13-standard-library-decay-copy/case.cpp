#include <type_traits>
#include <utility>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1,2,3};
  auto c = std::decay<int&>::type{5};
  bool a = std::is_same<decltype(c), int>::value;
  std::vector<std::decay<const int&>::type> w(v.begin(), v.end());
  std::cout << c << " " << w.size() << " " << a << "\n";
  return (a && c == 5 && w.size() == 3) ? 0 : 1;
}
