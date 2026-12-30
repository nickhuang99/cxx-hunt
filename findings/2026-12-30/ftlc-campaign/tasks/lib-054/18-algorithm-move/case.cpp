#include <algorithm>
#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> src{"a", "b"};
  std::vector<std::string> dst(2, "x");
  std::copy(std::make_move_iterator(src.begin()), std::make_move_iterator(src.end()), dst.begin());
  std::cout << dst[0] << dst[1] << "\n";
  return (dst[0] == "a" && dst[1] == "b") ? 0 : 1;
}
