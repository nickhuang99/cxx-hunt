#include <iterator>
#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> src{"a", "b", "c"};
  std::vector<std::string> dst(std::make_move_iterator(src.begin()), std::make_move_iterator(src.end()));
  std::cout << dst.size() << " " << dst[0] << dst[2] << "\n";
  return (dst.size() == 3 && dst[0] == "a" && dst[2] == "c") ? 0 : 1;
}
