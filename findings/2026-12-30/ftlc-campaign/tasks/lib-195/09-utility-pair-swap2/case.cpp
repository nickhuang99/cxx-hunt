#include <utility>
#include <iostream>
int main() {
  std::pair<int, std::string> a(1, "x"), b(2, "y");
  std::swap(a, b);
  std::cout << a.first << a.second << b.first << b.second << "\n";
  return (a.first == 2 && b.second == "x") ? 0 : 1;
}
