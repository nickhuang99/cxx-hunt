#include <tuple>
#include <iostream>
int main() {
  std::tuple<int, std::string, double> t(1, "ab", 3.5);
  std::cout << std::get<0>(t) << " " << std::get<1>(t) << " " << std::get<2>(t) << "\n";
  return (std::get<0>(t) == 1 && std::get<1>(t) == "ab" && std::get<2>(t) == 3.5) ? 0 : 1;
}
