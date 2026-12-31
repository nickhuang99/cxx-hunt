#include <utility>
#include <iostream>
int main() {
  std::pair<int, std::string> p(7, "x");
  std::cout << std::get<0>(p) << " " << std::get<1>(p) << "\n";
  return (std::get<0>(p) == 7 && std::get<1>(p) == "x") ? 0 : 1;
}
