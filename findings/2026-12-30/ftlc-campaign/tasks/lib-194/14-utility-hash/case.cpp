#include <functional>
#include <iostream>
#include <string>
int main() {
  std::hash<int> hi;
  std::hash<std::string> hs;
  std::cout << (hi(42) == hi(42)) << " " << (hs(std::string("abc")) == hs(std::string("abc"))) << "\n";
  return (hi(42) == hi(42) && hs(std::string("abc")) == hs(std::string("abc"))) ? 0 : 1;
}
