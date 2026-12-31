#include <utility>
#include <tuple>
#include <iostream>
int main() {
  std::pair<int, std::string> p(std::piecewise_construct,
                                std::forward_as_tuple(4),
                                std::forward_as_tuple("hi"));
  std::cout << p.first << " " << p.second << "\n";
  return (p.first == 4 && p.second == "hi") ? 0 : 1;
}
