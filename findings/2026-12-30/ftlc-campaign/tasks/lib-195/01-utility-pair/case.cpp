#include <utility>
#include <iostream>
int main() {
  std::pair<int, std::string> p(1, "a");
  std::cout << p.first << " " << p.second << "\n";
  return (p.first == 1 && p.second == "a") ? 0 : 1;
}
