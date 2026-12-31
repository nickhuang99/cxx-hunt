#include <tuple>
#include <iostream>
int main() {
  int x = 0; char c = 0;
  std::tie(x, c) = std::make_tuple(5, 'k');
  std::cout << x << c << "\n";
  return (x == 5 && c == 'k') ? 0 : 1;
}
